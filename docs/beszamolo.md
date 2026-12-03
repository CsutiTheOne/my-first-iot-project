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

### Áttekintés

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

### Eszközök

#### Raspberry PI

#### Felhasználói számítógép

#### RGB ledszalag

#### Fényérzékelő

#### Vízszint érzékelő



### Kommunikáció

BLE, MQTT

### 

## 