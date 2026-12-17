# Első IOT Projektem

Csutár Márk Tibor

LMVWRE

## Feladat & Specifikáció

A félév során egy otthoni automatizációkat megvalósító IOT projektet jelöltem ki célul, a következő automatizációkkal:

- **IOT Ébresztő:** A számítógépem egy beállított időben magától felébred, elindít egy spotify lejátszási listát és fokozatosan növeli a hangerőt. Emellett egy rgb ledszalag színét és fényességét fokozatosan állítva az ébresztő egy napfelkeltét szimulál. *Megjegyzés: Spotify és hangerő vezérlés egy régi projektem része, az önlab csak ennek az IOT-ba illesztésével és a led szalag vezérlésére terjed ki.* 
- **Vízszint érzékelő tartályban:** Egy (akár növény öntözésre is használható) vizes tartályban a vízszint egyszerű (üres, félig, teli) mérése. Ha a tartály kiürült az automatizáció emailben értesítést küld.
- **Fény érzékelés:** Egy photoresistor segítségével a környezeti fény mérését, a mért értékek aggregálását megvalósító automatizáció. Az aggregált értékek alapján beállítható, hogy az automatizáció emailben emaiben értesítést küldjön túl sok/kevés fény esetén.

**Kiegészítő feladatok az automatizációkhoz:** A konkrét feladatok végrehajtásán kívül további feladat egy felhasználói felület elkészítése, amin keresztül elérhetőek az automaticáziók beállításai és a szenzorok méréseinek megjelenítése.

**Motiváció:** Az IOT ébresztővel általánosan a hétköznapi reggeleket szeretném kellemesebbé tenni. A fény és vízszint érzékelő hátterében pedig a saját házi növényeim gondozásának technológiával való segítése áll.

## Megvalósítás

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

### Eszközök

#### Raspberry PI

Az automatizációkat vezérlő központi, IOT szerver. 

**Node-Red:** Az automatizációk összehangolására Node-Red mellett döntöttem, ami egy eredetileg IBM által fejlesztett, ma már nyílt forráskódú, (többynire) vizuális programozást támogató fejlesztői eszköz hardver eszközök, internetes szolgáltatások és APIk összehangolására. Telepítés után a helyi hálózaton, böngészőből érhető el a node-red fejlesztői felülete.

PI futtat továbbá egy PostreSQL adatbázist és Mosquitto MQTT broker-t a az üzenetek kezelésére.

Node-Red böngészős feléületén kívül a PI SSH-n keresztül érhető el.

**Emailes értesítések:** Itt tartom a legalkalmasabbnak megemlíteni, hogy az emailben történő értesítések megvalósítására szintén egy egyszerű python szkriptet hoztam létre, ami argumentumként veszi át az email szövegét. A tárgya mindig *Sensor notification*. Gmail a szolgáltató, a szkript google API key-el használhatja, és mindig saját magamnak küldi el.

#### Felhasználói számítógép

A saját felhasználói számítógépem hajtja végre az ébresztő hangos részét. A korábbi projektek során megvalósított spotify vezérlést egy shell szkript valósítja meg. IOT kompatibilissé tételhez ennek a szkriptnek az elindítására hoztam létre Python nyelven egy deamon-t, ami figyeli a beérkező MQTT üzeneteket.

**Számítógép automatikus felébresztése:** Említésre érdemes, hogy eredetileg Wake On Lan technológiával terveztem megvalósítani a számítógép automatikus ébresztését, hogy az aztán tudjon fülelni az üzenetekre. A kollégiumi hálózaton azonban ezek WOL üzenetek nem keltették fel a gépet, így stratégiát váltottam: rtcwake program segítségével a gép egy előre beállított időben felébreszthető. PI-n megvalósítottam egy NEXT nevű MQTT topic-ot, amin keresztül lekérdezhető, hogy a következő ébresztőhöz mikor kell felébrednie. Ezt a következő ébredési időpontot a gépem minden alvó állapotba lépés előtt lekérdezi és beállítja.

#### RGB ledszalag

Egyszerű RGB 12V-os ledszalag, egy bluetooth-on keresztül vezérelhető, ELK-BLEDOM (kínai) tápegységgel. A vezérlőhöz az interneten gyártói nem, de mások által visszefejtett dokumentáció a működéséről elérhető.

Példa: [ELK-BLEDDM Bluetooth LE protocol](https://github.com/elkhayder/ELK_BLEDOM)

A vezérléshez használt UUID-k ismeretében készítettem egy python szkriptet, ami parancssorból futtatva argumentumaként átveszi az eszköz MAC címét, és a végrehajtani kívánt vezérlést: ki/be kapcsolás & fényerő állítás mellett, egy ilyen vezérlési művelet a napkelte szimulálása állítható végrehajtási idővel. Ezt a python szkriptet meg lehet hívni node-red-ből, az ébresztő automatizációhoz való bekötésbe.

#### Fényérzékelő

Az ambiens fény méréséhez egy photoresistort kötöttem össze egy ESP8266 mikrovezérlővel. A vezérlő felprogramozás után 10 percenként kiolvassa a photoresistor által mért feszültséget, ezt egy százalékos értékre alakítja, és ezt a mért fény %-ot küldi MQTT-n a PI-nek.

![Fényérzékelő kapcsolás](./res/light_sensor.png)

#### Vízszint érzékelő

Mivel a vízszint érzékelőnek csak azt kell megállapítani, hogy a tartályban a víz tele/félig/üresen van, szofisztikált szenzorok helyett a tartályban az érzékelést 3 különböző magasságban elhelyezett vezetékkel oldom meg: 1 közös anode, 1 magasan és 1 alacsonyan elhelyezett cathode. A vezetékek között az áramkört a víz zárja be, amennyiben elégséges mennyiségű van benne. A vezetékeket egy ESP8266 mikrovezérlővel kötöttem össze, amit felprogramozva diszkrét időnként egy rövid mérést (elektrolízis minimalizálása érdekében) végez. A megállapított vízszintet pedig MQTT-n keresztül elküldi a PI-nek.

![Vízszint érzékelő kapcsolás](./res/water_level_sensor.png)


### Kommunikáció

A led szalag vezérlése bluetooth low energy protokollon keresztül, Rasperry PI által törtnéik. A többi eszköt a lokális hálózaton belül MQTT üzenetekkel kommunikál. Az MQTT broker a PI-n fut.

**MQTT Topicok:**
```text
Raspberry Pi (IoT szerver)
├── home/sensors/
│   ├── olla_1    – A víztartály mért vízszintje (0: üres, 1: alacsony, 2: magas)
│   └── light     – A mért fényintenzitás százalékban (0–100(%))
└── home/pc/alarm/
    └── next      – A következő ébresztési időpont lekérdezése

Laptop
└── home/pc/alarm/
    ├── start     – Az ébresztő elindítása
    ├── stop      – Az ébresztő leállítása
    └── next      – A következő ébresztési időpont fogadása
```



### Adatbázis 

Projektemben az adatbázisnak nincsen nagy súlya, pusztán a perzisztenciát garantálja, mind a felhasználói beállítások mind a beérkező szenzor mérések számára.
További előnye az aggregációs műveletek előre implementáltsága és az adatok elérése kényelmes, deklaratív módon.

2 adatbázis táblát vezettem be.
- Settings: A perziszensen tárolni kívánt beállításoknak (pl. ébresztő beosztása)
- sensors_readings: A szenzor mérések rögzítésére.

#### `sensor_readings`

| Mező | Adattípus | Leírás |
|---|---|---|
| `id` | Integer | A mérés egyedi azonosítója |
| `sensor` | String | A szenzor azonosító neve |
| `reading` | Float | A szenzor által mért érték |
| `timestamp` | Timestamp | A mérés időpontja |

#### `settings`

| Mező | Adattípus | Leírás |
|---|---|---|
| `id` | Integer | A beállítás egyedi azonosítója |
| `key` | String | A beállítás azonosító neve |
| `value` | String | Egyszerű konfigurációs érték |
| `json_value` | JSONB | Összetett konfigurációs érték |

### UI

Node-red az automatizációk kezelésén felül, dashboards2 pluginnal kiegészíthető, hogy böngészőből elérhető felhasználói felület megjelenítését is kezelje. Ezzel a pluginnal közvetlenül az automatizációk részeként tudtam a felületet megvalósítani, ami a node-red kényelmes vizuális programozása mellett még az információ áramlását is megkönnyítette.

![UI](./res/ui.png)

### Automatizálási folyamatok

Node-Red-ben minden eszközhöz 1-1 külön automatizációs flow-t vezettem be, kiegészítve egy közös flow-val ami pár globális változót és alapbeállítást inícalizál.

A megvalósított automatizációk fő funkcióit a teljesség igénye nélkül alább részletezem.

#### Ébresztő

1. A beállított időben indul. Hogy a gépnek biztosan tudjon fülelni az indítási üzenetre 2 percet vár.
2. MQTT-n keresztül elküldi a START üzenetet a számítógépnek. Az ébresztős hangos végrehajtását innen már a gépen futó daemon végzi.
3. Végül a már részletezett BLE vezérlő python szkriptet futtatja napfelkeltét szimuláltató argumentumokkal.

#### Vízszint érzékelő

1. MCU felől fogadott MQTT üzenetre indul, ami tartalmazza a mért értéket.
2. Ezt a mérést eltárolja adatbáziban. Ez a beszúrás váltja ki a UI-on látható grafikon frissítését is.
3. Az eltárolással párhuzamosan ha a mért érték 0 ÉS ez eltér a korábbiaktól, emailes értesítést küld.

#### Fényérzékelő

1. MCU felől fogadott MQTT üzenetre indul, ami tartalmazza a mért értéket.
2. Ezt a mérést eltárolja adatbáziban. Ez a beszúrás váltja ki a UI-on látható grafikon frissítését is.
3. A beérkezett üzenetre a fentivel párhuzamosan elvégez egy kiértékelést is (lásd lentebb), aminek eredményeképp továbbadja a UI-nak, hogy a fény mennyisége megfelelő-e vagy sem.

**Fénymennyiség kiértékelése:** Mivel a mérési értékek a napciklussal fluktuálnak, egy aggregáció alapul vétele mellett döntöttem. Némi kutatás után azt találtam, hogy a növényeket érő fényt egy *daily light integral* nevezetű mértékkel mérik, és miután szembesültem, hogy ehhez jóval szofisztikáltabb műszerek kellenek, azon kompromisszum mellett döntöttem, hogy a mért fény százalék, 1 héten keresztüli görbe alatti területét számítom ki.

Ezt az integrált utána öszevetettem egy beállítható határértékkel. A határértékek kiszámításához egy nagyon részletes, de fizetős növény információs API adta az inspirációt, ott az egyes fajták fényigényét 4 kategóra egyikébe sorolják: sun, part-sun, part-shade, shade. Hogy milyen integrált adnának a szenzoromon ezek a kategórák a következő becslést hajtottam végre: Köveztlenül szemrevételeztem, hogy hány százalékot mér a szenzor laikusan napos, félig árnyékos, stb. közegben. Ezután ezeknek megfelelően felparamétereztem egy szinusz függvényt, úgy, hogy az pont egy napéjegyenlőségkori 1 napciklusnyi szenzor olvasást utánozzon a feltételezett módon megvilágított környezetben.

Ilyen felparaméterezett szinusz függvények integráljainak kiszámításával számoltam ki a döntési határait a heti fény integrál alapján történő emailes értesítéshez.
