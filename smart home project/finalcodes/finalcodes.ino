/************************************************************
   SMART HOME AUTOMATION SYSTEM USING ESP32 + BLYNK
 ************************************************************/

// ---------------- BLYNK ----------------
#define BLYNK_TEMPLATE_ID "TMPL3yw8pEthK"
#define BLYNK_TEMPLATE_NAME "ESP32 SMART HOME"
#define BLYNK_AUTH_TOKEN "-aOW_3rUEmdYwEW-dmxAs5_IQp-ncRWC"


#define BLYNK_PRINT Serial

// ---------------- LIBRARIES ----------------

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include <DHT.h>
#include <Adafruit_NeoPixel.h>

// ---------------- WIFI ----------------


char ssid[] = "Lokesh..!";
char pass[] = "25802580";

// ---------------- PIN DEFINITIONS ----------------

// Relay
#define RELAY_LIGHT 21
#define RELAY_FAN   22

// Sensors
#define PIR_PIN     27
#define LDR_PIN     33
#define MQ5_PIN     34
#define RAIN_PIN    35
#define DHT_PIN     14

// Outputs
#define BUZZER      25
#define LED_LDR     2

// Servo
#define SERVO_DOOR   26
#define SERVO_WINDOW 15

// RFID
#define SS_PIN   5
#define RST_PIN  4

// NeoPixel
#define NEOPIXEL_PIN 13
#define NUMPIXELS 8

// ---------------- OBJECTS ----------------

DHT dht(DHT_PIN, DHT22);

MFRC522 rfid(SS_PIN, RST_PIN);

Servo doorServo;
Servo windowServo;

Adafruit_NeoPixel pixels(NUMPIXELS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// ---------------- THRESHOLDS ----------------

int ldrThreshold = 2000;

int gasThreshold = 400;

int rainThreshold = 500;

float tempThreshold = 35.0;

float humThreshold  = 80.0;

// ---------------- NEOPIXEL MODES ----------------

// 0 = DIM
// 1 = WARM
// 2 = BRIGHT
// 3 = OFF

int lightMode = 3;

// ---------------- RFID TAGS ----------------

byte tag1[4] = {0x86, 0x81, 0xF7, 0x05};

byte tag2[4] = {0xD4, 0xBA, 0x3E, 0x06};

// ---------------- BLYNK CONTROL ----------------

BLYNK_WRITE(V0) {

  int state = param.asInt();

  digitalWrite(RELAY_LIGHT, state ? LOW : HIGH);
}

BLYNK_WRITE(V1) {

  int state = param.asInt();

  digitalWrite(RELAY_FAN, state ? LOW : HIGH);
}

BLYNK_WRITE(V10) {

  lightMode = param.asInt();

  updateNeoPixel();
}

// ---------------- RFID UID CHECK ----------------

bool matchUID(byte *uid, byte *tag) {

  for (byte i = 0; i < 4; i++) {

    if (uid[i] != tag[i]) {

      return false;
    }
  }

  return true;
}

// ---------------- NORMAL NEOPIXEL ----------------

void updateNeoPixel() {

  // DIM

  if (lightMode == 0) {

    for (int i = 0; i < NUMPIXELS; i++) {

      pixels.setPixelColor(i, pixels.Color(0, 0, 40));
    }
  }

  // WARM

  else if (lightMode == 1) {

    for (int i = 0; i < NUMPIXELS; i++) {

      pixels.setPixelColor(i, pixels.Color(255, 140, 40));
    }
  }

  // BRIGHT

  else if (lightMode == 2) {

    for (int i = 0; i < NUMPIXELS; i++) {

      pixels.setPixelColor(i, pixels.Color(120, 120, 120));
    }
  }

  // OFF

  else {

    pixels.clear();
  }

  pixels.show();
}

// ---------------- ALERT RED FLASH ----------------

void flashRed() {

  for (int i = 0; i < NUMPIXELS; i++) {

    pixels.setPixelColor(i, pixels.Color(255, 0, 0));
  }

  pixels.show();

  delay(200);

  pixels.clear();

  pixels.show();

  delay(200);
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  // Pin Modes

  pinMode(RELAY_LIGHT, OUTPUT);

  pinMode(RELAY_FAN, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  pinMode(PIR_PIN, INPUT);

  pinMode(LED_LDR, OUTPUT);

  // Relay OFF initially

  digitalWrite(RELAY_LIGHT, HIGH);

  digitalWrite(RELAY_FAN, HIGH);

  digitalWrite(BUZZER, LOW);

  // Servo Setup

  doorServo.attach(SERVO_DOOR);

  windowServo.attach(SERVO_WINDOW);

  doorServo.write(0);

  windowServo.write(0);

  // RFID

  SPI.begin();

  rfid.PCD_Init();

  // DHT

  dht.begin();

  // NeoPixel

  pixels.begin();

  pixels.setBrightness(80);

  pixels.clear();

  pixels.show();

  // Blynk

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("SMART HOME SYSTEM STARTED");
}

// ---------------- LOOP ----------------

void loop() {

  Blynk.run();

  bool alert = false;

  // ---------------- SENSOR VALUES ----------------

  int ldrValue  = analogRead(LDR_PIN);

  int gasValue  = analogRead(MQ5_PIN);

  int rainValue = analogRead(RAIN_PIN);

  int motion    = digitalRead(PIR_PIN);

  float temp = dht.readTemperature();

  float hum  = dht.readHumidity();

  // ---------------- LDR AUTO LIGHT ----------------

  if (ldrValue < ldrThreshold) {

    digitalWrite(LED_LDR, HIGH);

    Blynk.virtualWrite(V2, "DARK");
  }

  else {

    digitalWrite(LED_LDR, LOW);

    Blynk.virtualWrite(V2, "BRIGHT");
  }

  // ---------------- PIR MOTION ----------------

  if (motion == HIGH) {

    alert = true;

    Blynk.virtualWrite(V3, "MOTION DETECTED");
  }

  // ---------------- MQ5 GAS SENSOR ----------------

  if (gasValue > gasThreshold) {

    alert = true;

    Blynk.virtualWrite(V4, "GAS ALERT");
  }

  // ---------------- RAIN SENSOR ----------------

  if (rainValue < rainThreshold) {

    // CLOSE WINDOW + DOOR

    doorServo.write(90);

    windowServo.write(90);

    Blynk.virtualWrite(V5, "RAIN DETECTED");
  }

  else {

    doorServo.write(0);

    windowServo.write(0);
  }

  // ---------------- DHT22 ----------------

  if (!isnan(temp) && !isnan(hum)) {

    Blynk.virtualWrite(V6, temp);

    Blynk.virtualWrite(V7, hum);

    if (temp > tempThreshold ||
        hum > humThreshold) {

      alert = true;

      Blynk.virtualWrite(V8, "TEMP/HUM ALERT");
    }
  }

  // ---------------- RFID ----------------

  if (rfid.PICC_IsNewCardPresent() &&
      rfid.PICC_ReadCardSerial()) {

    bool authorized = false;

    if (matchUID(rfid.uid.uidByte, tag1) ||
        matchUID(rfid.uid.uidByte, tag2)) {

      authorized = true;
    }

    // -------- AUTHORIZED --------

    if (authorized) {

      Blynk.virtualWrite(V9, "AUTHORIZED");

      // OPEN MAIN DOOR

      doorServo.write(90);

      delay(3000);

      // CLOSE MAIN DOOR

      doorServo.write(0);
    }

    // -------- ACCESS DENIED --------

    else {

      Blynk.virtualWrite(V9, "ACCESS DENIED");

      alert = true;

      Blynk.logEvent(
        "rfid_alert",
        "Unauthorized RFID Access Attempt!"
      );
    }

    rfid.PICC_HaltA();
  }

  // ---------------- FINAL ALERT CONTROL ----------------

  if (alert) {

    digitalWrite(BUZZER, HIGH);

    flashRed();
  }

  else {

    digitalWrite(BUZZER, LOW);

    updateNeoPixel();
  }

  delay(200);
}