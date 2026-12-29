
# Semafor chutí
# Návod na realizáciu IoT projektu

## 1. Predstavenie projektu

**Semafor chutí** je interaktívne hlasovacie zariadenie určené do školskej jedálne. Umožňuje žiakom jednoducho, rýchlo a zábavne vyjadriť, ako im chutil obed.

Zariadenie využíva mikrokontrolér ESP32, RFID čítačku, OLED displej, tri farebné tlačidlá a zvukovú signalizáciu.

Žiak priloží svoj RFID čip a následne stlačením jedného z troch tlačidiel ohodnotí obed.

Cieľom projektu je získavať spätnú väzbu, ktorá môže pomôcť vedúcej školskej jedálne pri vyhodnocovaní spokojnosti žiakov so školským stravovaním.

## 2. Potrebné súčiastky

- ESP32 DOIT DEVKIT V1 – 1 ks
- RFID čítačka RC522 – 1 ks
- RFID čipy alebo karty
- OLED displej SSD1306 – 1 ks
- Bzučiak – 1 ks
- Zelené tlačidlo – 1 ks
- Žlté tlačidlo – 1 ks
- Červené tlačidlo – 1 ks
- Breadboard – 1 ks
- Prepojovacie vodiče
- USB kábel
- Počítač s Arduino IDE
- Wi-Fi pripojenie

Voliteľne je možné vytvoriť ochrannú krabičku pomocou 3D tlače.

## 3. Zapojenie elektroniky

Jednotlivé súčiastky sú prepojené s ESP32 pomocou kontaktného poľa a prepojovacích vodičov.

### RFID čítačka RC522

| RC522 | ESP32 |
|---|---|
| SDA/SS | GPIO 5 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| RST | GPIO 4 |
| 3.3V | 3V3 |
| GND | GND |

Pin IRQ sa nepoužíva.

**Upozornenie:** RFID čítačka RC522 sa napája napätím 3,3 V.

### OLED displej

| OLED | ESP32 |
|---|---|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| VCC | Napájanie podľa špecifikácie modulu |
| GND | GND |

Displej komunikuje prostredníctvom zbernice I2C.

### Hlasovacie tlačidlá

| Tlačidlo | GPIO |
|---|---|
| CHUTILO | 25 |
| PRIEMERNE | 26 |
| NECHUTILO | 27 |

Tlačidlá sú zapojené medzi príslušný GPIO pin a GND. Program používa vnútorné pull-up rezistory (`INPUT_PULLUP`).

### Bzučiak

Ovládací pin bzučiaka je pripojený na GPIO 32. Druhý vývod je pri vhodnom aktívnom bzučiaku pripojený na GND.

## 4. Príprava vývojového prostredia

Na programovanie zariadenia sa používa Arduino IDE.

Postup:

1. Nainštalujeme Arduino IDE.
2. Pridáme podporu dosiek ESP32.
3. Vyberieme dosku DOIT ESP32 DEVKIT V1.
4. Pripojíme ESP32 k počítaču pomocou USB kábla.
5. Vyberieme správny sériový port.

### Použité knižnice

- WiFi
- WiFiClientSecure
- HTTPClient
- Wire
- SPI
- Adafruit GFX Library
- Adafruit SSD1306
- MFRC522

Potrebné knižnice nainštalujeme prostredníctvom správcu knižníc Arduino IDE.

## 5. Nahratie programu

1. V Arduino IDE otvoríme súbor `zariadenie_hlasovanie_github.ino`.
2. Doplníme názov Wi-Fi siete a heslo.
3. Doplníme adresu webovej aplikácie Google Apps Script.
4. Nastavíme vlastný prístupový token.
5. Program skompilujeme a nahráme do ESP32.
6. V Serial Monitore overíme úspešné pripojenie k Wi-Fi.


## 6. Princíp fungovania zariadenia

Po zapnutí sa ESP32 pripojí k Wi-Fi a OLED displej zobrazí výzvu na priloženie RFID čipu.

### Priebeh hlasovania

1. Žiak priloží svoj RFID čip k čítačke RC522.
2. ESP32 načíta UID čipu.
3. Program skontroluje, či už bol tento čip v daný deň použitý na hlasovanie.
4. Ak čip ešte nehlasoval, žiak môže vybrať hodnotenie:
   -  **CHUTILO** – obed mi chutil.
   -  **PRIEMERNE** – obed bol priemerný.
   -  **NECHUTILO** – obed mi nechutil.
5. Po stlačení tlačidla ESP32 odošle hodnotenie prostredníctvom Wi-Fi.
6. Google Apps Script spracuje prijaté hodnotenie a zapíše ho do Google Sheets.
7. OLED displej zobrazí potvrdenie a bzučiak poskytne zvukovú signalizáciu.

### Ochrana proti opakovanému hlasovaniu

Zariadenie si v pamäti ESP32 uchováva informáciu o RFID čipoch, ktoré už hlasovali.

Ak žiak priloží čip, s ktorým už v daný deň hlasoval:

- ESP32 rozpozná opakované hlasovanie.
- Na OLED displeji sa zobrazí upozornenie **„Dnes si už hlasoval!“**.
- Zariadenie neumožní ďalší výber hodnotenia.
- **Ďalší hlas sa neodošle do Google Sheets.**

Týmto spôsobom sa zabraňuje opakovanému hlasovaniu počas prevádzky zariadenia.

Lokálny zoznam použitých čipov sa po reštarte ESP32 vymaže. Pre zachovanie ochrany aj po reštarte by bolo potrebné doplniť trvalé uchovávanie informácie o hlasovaní.

## 7. Prepojenie s Google Sheets

Na zaznamenávanie výsledkov sa využíva služba **Google Sheets (Tabuľky Google)**.

Prostredníctvom Google Apps Script je vytvorená webová aplikácia, ktorá prijíma údaje od ESP32.

Pri úspešnom hlasovaní sa do tabuľky zapíše hodnotenie obeda.

Google Sheets umožňuje:

- Evidovať jednotlivé hodnotenia.
- Spočítať počet hlasov CHUTILO, PRIEMERNE a NECHUTILO.
- Vytvárať grafy spokojnosti.
- Vyhodnocovať výsledky školského stravovania.

## 8. Spracovanie údajov a anonymita hlasovania

Zariadenie je navrhnuté tak, aby sa pri vyhodnocovaní výsledkov neukladali osobné údaje žiakov.

RFID čip sa používa na rozpoznanie opakovaného hlasovania.

**ESP32 kontroluje, či už daný čip hlasoval. Ak áno, ďalší hlas neodošle do Google Sheets.**

Do Google Sheets sa ukladajú iba hodnotenia obedov, bez mena žiaka a bez identifikačného čísla RFID čipu.

UID čipu sa spracúva v zariadení na účely kontroly opakovaného hlasovania. Do tabuľky s výsledkami sa nezapisuje.

Výsledky v Google Sheets tak predstavujú anonymný prehľad hodnotení obedov.


## 9. Fotodokumentácia

Fotodokumentácia projektu bude obsahovať:

- Celkový pohľad na zapojené zariadenie.
- Zapojenie RFID čítačky.
- OLED displej a bzučiak.
- Tri farebné hlasovacie tlačidlá.
- Celkové prepojenie súčiastok s ESP32.

Fotografie budú doplnené do repozitára projektu.

## 10. Záver

Projekt **Semafor chutí** predstavuje praktické využitie internetu vecí v školskom prostredí.

Spája programovanie, elektroniku, RFID technológiu, bezdrôtovú komunikáciu a spracovanie výsledkov hlasovania.

Zariadenie umožňuje žiakom jednoduchým spôsobom vyjadriť názor na školský obed a poskytuje vedúcej jedálne podklady na vyhodnocovanie spokojnosti so školským stravovaním.
