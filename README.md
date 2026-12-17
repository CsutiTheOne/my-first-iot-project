my-first-iot-project
====================

My fist iot project for university independent project.

Including everything I worked on: IOT alarm, Water Level Sensor, Light Sensor, and the Node-Red automations running on a raspberry pi.

## Structure of repo

The different compunents of the project are available under the following folders.

- `Laptop/`: Extension for the alarm running on my personal laptop to make alarm IOT compatible.
- `nodeMCUs/`: The scripts flashed onto the nodeMCUs.
- `scripts/`: Utility scripts used within automations.
- `/`: In root of the repo available the flows used by node-red

To have an idea what each component actually does, read the documentations in `docs/`

## Instalation

### NodeMCU flashing

Flash the wanted .ino file to your desired MCU using Arduino IDE.

### IOT Alarm

Create a user level `.service` invoking the python daemon.
Mine was under `~/.config/.systemd/`

*Note: The shell script that starts spotify and controlls the PC's output volume is outside of the scope of this project, so is not included*

### Node-Red

1. **Preqs:** Install each according their own documentation.
    - Mosquitto MQTT broker
    - PostgreSQL
2. Then install node-red according their documentation.

Once installed, node-red in its web ui offers on option to clone a git repository. Clone this repo, and all the implemented automations should be visible.

