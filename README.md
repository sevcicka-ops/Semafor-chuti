
# Semafor chutí
**IoT projekt – interaktívne zariadenie na hodnotenie školských obedov**

## O projekte

**Semafor chutí** je inteligentné hlasovacie zariadenie určené do školskej jedálne. Umožňuje žiakom jednoducho, rýchlo a zábavne vyjadriť, ako im chutil obed.

Zariadenie je umiestnené pri východe zo školskej jedálne. Žiaci pri odchode priložia svoj RFID čip a pomocou jedného z troch farebných tlačidiel ohodnotia obed.

Cieľom projektu je získavať anonymnú spätnú väzbu, ktorá môže pomôcť vedúcej školskej jedálne pri vyhodnocovaní spokojnosti žiakov a zlepšovaní kvality školského stravovania.

## Ako zariadenie funguje?

1. **Identifikácia žiaka:** Žiak priloží svoj RFID čip k čítačke RC522.
2. **Kontrola hlasovania:** Zariadenie skontroluje, či už daný čip v príslušný deň hlasoval.
3. **Výber hodnotenia:** Ak žiak ešte nehlasoval, môže stlačiť jedno z troch tlačidiel:
   - **CHUTILO** – obed mi chutil.
   - **PRIEMERNE** – obed bol priemerný.
   - **NECHUTILO** – obed mi nechutil.
4. **Potvrdenie hlasu:** OLED displej zobrazí informáciu o zaznamenaní hlasovania a bzučiak poskytne zvukovú signalizáciu.
5. **Ochrana proti opakovanému hlasovaniu:** Ak žiak priloží čip, s ktorým už v daný deň hlasoval, na displeji sa zobrazí upozornenie **„Dnes si už hlasoval!“**. Zariadenie ďalší hlas nezapočíta ani neodošle.
6. **Odoslanie výsledkov:** Zaznamenané hodnotenie sa prostredníctvom Wi-Fi odošle do online tabuľky Google Sheets.

## Zobrazenie výsledkov

Výsledky hlasovania sa zhromažďujú v ** Google Sheets**.

Tabuľka umožňuje sledovať počty jednotlivých hodnotení, vyhodnocovať spokojnosť žiakov a vytvárať prehľadné grafy.

Vedúca školskej jedálne tak môže získať spätnú väzbu o kvalite obedov bez manuálneho počítania hlasov.

## Použité súčiastky

- ESP32 – mikrokontrolér s Wi-Fi.
- RFID RC522 – čítačka identifikačných čipov.
- OLED displej – zobrazovanie pokynov a upozornení.
- Tri farebné tlačidlá – hodnotenie obeda.
- Bzučiak – zvuková signalizácia.
- Breadboard – kontaktné pole.
- Prepojovacie vodiče.
- Ochranná krabička navrhnutá na 3D tlač.

## Použité technológie

- Arduino IDE a programovací jazyk C++.
- Wi-Fi komunikácia.
- RFID identifikácia.
- Google Sheets.
- Google Apps Script.
- 3D modelovanie a 3D tlač.

## Ochrana údajov

Zariadenie využíva RFID identifikáciu na kontrolu opakovaného hlasovania.

Pri spracovaní výsledkov sa počíta s oddelením identifikácie čipu od samotného hodnotenia, aby vedúca jedálne pracovala s anonymnými výsledkami.

## Informácie o projekte

**Názov:** Semafor chutí

**Podnadpis:** Každý obed si zaslúži tvoj hlas!

**Predmet:** Internet vecí (IoT)

**Štúdium:** Rozširujúce štúdium informatiky

**Charakter projektu:** Vzdelávací IoT projekt
