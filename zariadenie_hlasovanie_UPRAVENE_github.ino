#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MFRC522.h>

// ----- DOPLN SVOJE UDAJE -----
const char* WIFI_SSID  = "NAZOV WIFI";
const char* WIFI_HESLO = "HESLO WIFI";
const char* SCRIPT_URL = "SEM_VLOZ_WEB_APP_URL";
// -----------------------------

const int BZUCIAK = 32;                 // pin bzuciaka
const int TLACIDLA[3] = {25, 26, 27};
const char* HLASY[3]  = {"chutilo", "priemerne", "nechutilo"};

// OLED (I2C: SDA = 21, SCL = 22)
#define SIRKA 128
#define VYSKA 64
Adafruit_SSD1306 display(SIRKA, VYSKA, &Wire, -1);
bool oledOk = false;

// RC522 (SPI: SCK=18, MOSI=23, MISO=19)
#define SS_PIN  5
#define RST_PIN 4
MFRC522 rfid(SS_PIN, RST_PIN);

// Lokalny zoznam UID, ktore uz dnes hlasovali (vymaze sa pri restarte ESP32)
const int MAX_HLASOV = 300;
String dnesneUID[MAX_HLASOV];
int pocetDnesnych = 0;

String aktualneUID = "";
unsigned long casNacitaniaCipu = 0;
const unsigned long TIMEOUT_CIPU_MS = 15000;

bool uzDnesHlasoval(const String& uid) {
  for (int i = 0; i < pocetDnesnych; i++) {
    if (dnesneUID[i] == uid) return true;
  }
  return false;
}

void ulozDnesnyUID(const String& uid) {
  if (uzDnesHlasoval(uid)) return;
  if (pocetDnesnych < MAX_HLASOV) {
    dnesneUID[pocetDnesnych++] = uid;
  }
}

void oledCakajNaCip() {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.println("Priloz");
  display.println("cip/kartu");
  display.display();
}

void oledOtazka(const String& uid) {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("CIP: ");
  display.println(uid);

  display.setTextSize(2);
  display.setCursor(0, 18);
  display.println("Ako ti");
  display.println("chutilo?");
  display.display();
}

void oledOdosielam(const char* hlas) {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 8);
  display.println(hlas);
  display.setTextSize(1);
  display.setCursor(0, 40);
  display.println("Odosielam...");
  display.display();
}

void oledDuplicita() {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 4);
  display.println("Dnes si uz");
  display.println("hlasoval!");
  display.display();
}

void oledVysledok(const char* hlas, bool ok) {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  if (ok) {
    display.setTextSize(2);
    display.setCursor(0, 4);
    display.println("Dakujem");
    display.println("za tvoj");
    display.println("hlas");
  } else {
    display.setTextSize(2);
    display.setCursor(0, 2);
    display.println(hlas);
    display.setTextSize(1);
    display.setCursor(0, 32);
    display.println("Chyba odoslania.");
    display.println("Skus znova.");
  }
  display.display();
}

void pipni(int pocet) {
  for (int i = 0; i < pocet; i++) {
    digitalWrite(BZUCIAK, HIGH);
    delay(150);
    digitalWrite(BZUCIAK, LOW);
    delay(150);
  }
}

String nacitajUID() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return "";
  }

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  return uid;
}

void odosli(const char* hlas, const String& uid) {
  oledOdosielam(hlas);
  pipni(1);

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.setTimeout(5000);
  String url = String(SCRIPT_URL) + "?token=SEM_VLOZ_TOKEN&hlas=" + hlas + "&uid=" + uid;

  http.begin(client, url);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  int kod = http.GET();
  String odpoved = http.getString();
  odpoved.trim();
  http.end();

  if (odpoved == "OK") {
    Serial.println("Zapisane");
    ulozDnesnyUID(uid);
    oledVysledok(hlas, true);
  } else if (odpoved == "DUPLICIT") {
    Serial.println("Dnes uz hlasoval (server)");
    ulozDnesnyUID(uid);
    oledDuplicita();
    pipni(3);
  } else {
    Serial.print("Chyba: ");
    Serial.println(kod);
    oledVysledok(hlas, false);
    pipni(2);
  }

  delay(2000);
  rfid.PCD_Init();
  aktualneUID = "";
  oledCakajNaCip();
}

void setup() {
  Serial.begin(115200);
  pinMode(BZUCIAK, OUTPUT);
  for (int i = 0; i < 3; i++) {
    pinMode(TLACIDLA[i], INPUT_PULLUP);
  }

  Wire.begin(21, 22);
  oledOk = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (oledOk) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 24);
    display.println("Pripajam Wi-Fi...");
    display.display();
  }

  SPI.begin();
  rfid.PCD_Init();

  WiFi.begin(WIFI_SSID, WIFI_HESLO);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Pripravene, priloz cip");
  oledCakajNaCip();
  pipni(2);
}

void loop() {
  // 1. Cakanie na nacitanie cipu
  if (aktualneUID == "") {
    String uid = nacitajUID();
    if (uid != "") {
      Serial.print("UID: ");
      Serial.println(uid);

      // Okamzita kontrola v pamati ESP32 - ziadny odoslany hlas
      if (uzDnesHlasoval(uid)) {
        Serial.println("Dnes uz hlasoval (lokalne)");
        oledDuplicita();
        pipni(3);
        delay(2000);
        rfid.PCD_Init();
        oledCakajNaCip();
        return;
      }

      aktualneUID = uid;
      casNacitaniaCipu = millis();
      pipni(1);
      oledOtazka(aktualneUID);
    }
    return;
  }

  // 2. Vyprsi cas na hlasovanie -> reset na cip
  if (millis() - casNacitaniaCipu > TIMEOUT_CIPU_MS) {
    aktualneUID = "";
    oledCakajNaCip();
    return;
  }

  // 3. Hlasovanie tlacidlami
  for (int i = 0; i < 3; i++) {
    if (digitalRead(TLACIDLA[i]) == LOW) {
      Serial.print(aktualneUID);
      Serial.print(" -> ");
      Serial.println(HLASY[i]);
      odosli(HLASY[i], aktualneUID);
      while (digitalRead(TLACIDLA[i]) == LOW) delay(10);
    }
  }
}