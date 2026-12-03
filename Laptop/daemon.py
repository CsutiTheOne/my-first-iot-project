#!/usr/bin/env python3

import os
import signal
import subprocess
import sys
import threading
from time import sleep
import paho.mqtt.client as mqtt


# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

BROKER = "10.180.130.2"       # Raspberry Pi IP
PORT = 1883

ALARM_SCRIPT = "/usr/local/bin/alarm.sh"
LOG_FILE = "/home/csuti/Development/Onlab1/AlarmService/lastAlarmScript.log"

TOPIC_START = "home/pc/alarm/start"
TOPIC_STOP = "home/pc/alarm/stop"
TOPIC_NEXT = "home/pc/alarm/next"
TOPIC_NEXT_REQUEST = "home/pi/alarm/next"


# ---------------------------------------------------------------------------
# Alarm process
# ---------------------------------------------------------------------------

alarm_process = None


def _reap_alarm(proc):
    """Wait for the alarm process to finish and reap it to prevent zombies."""
    global alarm_process
    proc.wait()
    if alarm_process is proc:
        alarm_process = None


def start_alarm():
    global alarm_process

    sleep(62)
    try:
        client.publish(
            topic=TOPIC_NEXT_REQUEST,
            payload=""
        )
        print("Next wake up time requested from Raspberry Pi")
    except Exception as e:
        print(f"Error occurred while requesting next wake up time: {e}")

    if alarm_process is not None:
        if alarm_process.poll() is None:
            print("Alarm already running")
            return
        else:
            # It was manually killed / exited
            alarm_process = None
    
    with open(LOG_FILE, "w") as log:
        alarm_process = subprocess.Popen(
            [ALARM_SCRIPT],
            start_new_session=True,
            stdout=log,
            stderr=subprocess.STDOUT
        )

    # Spawn reaper thread so alarm.sh is cleaned up as soon as it exits
    threading.Thread(target=_reap_alarm, args=(alarm_process,), daemon=True).start()

    print(f"Alarm started, PID={alarm_process.pid}")


def stop_alarm():
    global alarm_process

    if alarm_process is None:
        print("No alarm process known")
        return

    # If it already finished, reap and clear
    if alarm_process.poll() is not None:
        print(f"Alarm process {alarm_process.pid} already exited")
        alarm_process = None
        return

    try:
        pgid = os.getpgid(alarm_process.pid)

        print(f"Stopping alarm process group {pgid}")

        os.killpg(pgid, signal.SIGTERM)

        try:
            alarm_process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            print("Alarm did not stop, sending SIGKILL")
            os.killpg(pgid, signal.SIGKILL)
            alarm_process.wait()

    except ProcessLookupError:
        print("Alarm process is already stopped")
    finally:
        alarm_process = None


def ready_alarm(payload):
    # Handle setting next wake up time & maintenance wake ups
    # command: sudo rtcwake -m no -t "$(date -d 'today +{}' +%s)"
    try:
        date_proc = subprocess.run(
            ["date", "-d", f"today +{payload}", "+%s"],
            capture_output=True,
            text=True,
            check=True
        )
        timestamp = date_proc.stdout.strip()

        subprocess.run([
            "sudo", "-n", "rtcwake",
            "-m", "no",
            "-t", timestamp
        ], check=True, capture_output=True, text=True)
        print(f"Next wake up set for: {timestamp} (today +{payload})")

    except subprocess.CalledProcessError as e:
        err = e.stderr.strip() if e.stderr else str(e)
        print(f"Failed to set wake alarm with payload '{payload}': {err}")
    except Exception as e:
        print(f"Error setting wake alarm: {e}")

    # with open("/sys/class/rtc/rtc0/wakealarm", 'r') as f:
    #     next_wake = f.read().strip()
    #     # if not set = ""

    # with open("/home/csuti/Development/Onlab1/AlarmService/last_awaken", "r") as f:
    #     last_awaken = f.read().strip()
    #     print(last_awaken)
    


# ---------------------------------------------------------------------------
# MQTT
# ---------------------------------------------------------------------------

def on_connect(client, userdata, flags, reason_code, properties):
    print(f"Connected to MQTT broker: {reason_code}")

    client.subscribe(TOPIC_START)
    client.subscribe(TOPIC_STOP)
    client.subscribe(TOPIC_NEXT)

    print(f"Subscribed to:")
    print(f"  {TOPIC_START}")
    print(f"  {TOPIC_STOP}")
    print(f"  {TOPIC_NEXT}")


def on_message(client, userdata, message):
    payload = message.payload.decode("utf-8").strip()

    print(f"MQTT: {message.topic} -> {payload}")

    if message.topic == TOPIC_START:
        if payload in ("start", ""):
            start_alarm()

    elif message.topic == TOPIC_STOP:
        if payload in ("stop", ""):
            stop_alarm()

    elif message.topic == TOPIC_NEXT:
        ready_alarm(payload)

client = mqtt.Client(
    mqtt.CallbackAPIVersion.VERSION2,
    client_id="bedroom-pc"
)

client.on_connect = on_connect
client.on_message = on_message


# ---------------------------------------------------------------------------
# Shutdown
# ---------------------------------------------------------------------------

def shutdown(signum, frame):
    print("Shutting down MQTT daemon...")

    # Stop the alarm process if daemon is stopped
    stop_alarm()

    client.disconnect()
    sys.exit(0)


signal.signal(signal.SIGTERM, shutdown)
signal.signal(signal.SIGINT, shutdown)


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

print(f"Connecting to MQTT broker {BROKER}:{PORT}")

client.connect_async(BROKER, PORT, 60)

# retry_first_connection=True means that starting the PC daemon before
# the Raspberry Pi/broker is available is OK.
client.loop_forever(retry_first_connection=True)