# Első IOT Projektem

Csutár Márk Tibor

LMVWRE

## Feladat & Specifikáció

A félév során egy otthoni automatizációkat megvalósító IOT projektet jelöltem ki célul, a következő automatizációkkal:

- **IOT Ébresztő:** A számítógépem egy beállított időben magától felébred, elindít egy spotify lejátszási listát és fokozatosan növeli a hangerőt. Emellett egy rgb ledszalag színét és fényességét fokozatosan állítva az ébresztő egy napfelkeltét szimulál. *Megjegyzés: Spotify és hangerő vezérlés egy régi projektem része, az önlab csak ennek az IOT-ba illesztésével és a led szalag vezérlésére terjed ki.* 
- **Vízszint érzékelő tartályban:** Egy (akár növény öntözésre is használható) vizes tartályban a vízszint egyszerű (üres, félig, teli) mérése. Ha a tartály kiürült az automatizáció emailben értesítést küld.
- **Fény érzékelés:** Egy photoresistor segítségével a környezeti fény mérését, a mért értékek aggregálását megvalósító automatizáció. Az aggregált értékek alapján beállítható, hogy az automatizáció emailben emaiben értesítést küldjön túl sok/túl kevés fény esetén.

**Kiegészítő feladatok az automatizációkhoz:** A konkrét feladatok végrehajtásán kívül további feladat egy felhasználói felület elkészítése, amin keresztül elérhetőek az automaticáziók beállításai és a szenzorok méréseinek megjelenítése.

## Megvalósítás

### Használt Eszközök

#### Raspberry PI

Az automatizációkat vezérlő központi, IOT szerver. 

**Node-Red:** Az automatizációk összehangolására Node-Red mellett döntöttem, ami egy eredetileg IBM által fejlesztett, ma már nyílt forráskódú, (többynire) vizuális programozást támogató fejlesztői eszköz hardver eszközök, internetes szolgáltatások és APIk összehangolására. Telepítés után a helyi hálózaton, böngészőből érhető el a node-red fejlesztői felülete.

PI futtat továbbá egy PostreSQL adatbázist és Mosquitto MQTT broker-t a az üzenetek kezelésére.

Node-Red böngészős feléületén kívül a PI SSH-n keresztül érhető el.

#### Felhasználói számítógép

A saját felhasználói számítógépem hajtja végre az ébresztő hangos részét. A korábbi projektek során megvalósított spotify vezérlést egy shell szkript valósítja meg. IOT kompatibilissé tételhez ennek a szkriptnek az elindítására hoztam létre Python nyelven egy deamon-t, ami figyeli a beérkező MQTT üzeneteket.

**Számítógép automatikus felébresztése:** Említésre érdemes, hogy eredetileg Wake On Lan technológiával terveztem megvalósítani a számítógép automatikus ébresztését, hogy az aztán tudjon fülelni az üzenetekre. A kollégiumi hálózaton azonban ezek WOL üzenetek nem keltették fel a számítógépet így stratégiát váltottam: rtcwake program segítségével a gép egy előre beállított időben felébreszthető. PI-n megvalósítottam egy NEXT nevű MQTT topic-ot, amin keresztül lekérdezhető, hogy a következő ébresztőhöz mikor kell felébrednie a számítógépnek. Ez a következő ébredési időpontot a gépem minden alvó állapotba lépés előtt lekérdezi és beállítja.

#### RGB ledszalag

#### Fényérzékelő

Az ambiens fény méréséhez egy photoresistort kötöttem össze egy ESP8266 mikrovezérlővel. A vezérlő felprogramozás után 10 percenként kiolvassa a photoresistor által mért feszültséget, ezt egy százalékos értékre alakítja, és ezt a mért fény %-ot küldi MQTT-n a PI-nek.

![Fényérzékelő kapcsolás](./res/light_sensor.png)

#### Vízszint érzékelő

Mivel a vízszint érzékelőnek csak azt kell megállapítani, hogy a tartályban a víz tele/félig/üresen van, szofisztikált szenzorok helyett a tartályban az érzékelést 3 különböző magasságban elhelyezett vezetékkel oldom meg: 1 közös anode, 1 magasan és 1 alacsonyan elhelyezett cathode. A vezetékek között az áramkört a víz zárja be, amennyiben elégséges mennyiségű van benne. A vezetékeket egy ESP8266 mikrovezérlővel kötöttem össze, amit felprogramozva diszkrét időkben elvégez egy rövid mérést (elektrolízis minimalizálása érdekében), a megállapított vízszintet pedig MQTT-n keresztül elküldi a PI-nek.

![Vízszint érzékelő kapcsolás](./res/water_level_sensor.png)

### UI



### Eszközök és szolgáltatásaik áttekintése

```mermaid
flowchart LR
    WATER["NodeMCU #1<br/>Water level sensor"]
    LIGHT["NodeMCU #2<br/>Light level sensor"]

    PI["Raspberry Pi<br/><b>IoT Server</b><br/><br/>Automation orchestration<br/>Web dashboard<br/>Data storage"]

    LED["RGB LED Strip<br/>Sunrise simulation"]
    LAPTOP["Laptop<br/>Music alarm"]
    INTERNET(["Internet"])

    WATER -->|Water level readings| PI
    LIGHT -->|Light level readings| PI

    PI -->|Color and brightness control| LED
    PI -->|Start/stop alarm| LAPTOP
    LAPTOP <-->|Wake-up schedule| PI
    PI -->|Email notifications| INTERNET
```




### Kommunikáció

BLE, MQTT

### Adatbázis 

### 

## 