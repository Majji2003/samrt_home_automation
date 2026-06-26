/************************************************************
   SMART HOME AUTOMATION SYSTEM USING ESP32 + BLYNK
   FINAL VERSION WITH NEOPIXEL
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

char ssid[] = "89P13";
char pass[] = "12345678";

// ---------------- PIN DEFINITIONS ----------------

// Relay
#define RELAY_LIGHT 21
#define RELAY_FAN   22

// Sensors
#define LDR_PIN     33
#define MQ2_PIN     34
#define RAIN_PIN    35
#define DHT_PIN     14

// Outputs
#define BUZZER      25
#define LED_LDR     2

// Servo
#define SERVO_DOOR   26
#define SERVO_WINDOW 17

// RFID
#define SS_PIN   5
#define RST_PIN  4

// ---------------- NEOPIXEL ----------------

#define NEOPIXEL_PIN 13
#define NUM_PIXELS   16

// ---------------- OBJECTS ----------------

DHT dht(DHT_PIN, DHT22);

MFRC522 rfid(SS_PIN, RST_PIN);

Servo doorServo;
Servo windowServo;

Adafruit_NeoPixel pixels(
  NUM_PIXELS,
  NEOPIXEL_PIN,
  NEO_GRB + NEO_KHZ800
);

// ---------------- THRESHOLDS ----------------

int ldrThreshold = 2000;
int gasThreshold = 300;
int rainThreshold = 2000;

float tempThreshold = 37.0;
float humThreshold  = 85.0;

// ---------------- RGB MODES ----------------

// 0 = DIM BLUE
// 1 = WARM YELLOW
// 2 = BRIGHT WHITE
// 3 = OFF

int lightMode = 3;

// ---------------- RFID TAGS ----------------

byte tag1[4] = {0x86, 0x81, 0xF7, 0x05};

byte tag2[4] = {0xD4, 0xBA, 0x3E, 0x06};

byte tag3[4] = {0xCE, 0x64, 0xF8, 0x8B};

byte tag4[4] = {0x0F, 0xF5, 0x02, 0x8C};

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

// ---------------- NEOPIXEL FUNCTION ----------------

void setNeoPixel(int r, int g, int b) {

  for(int i = 0; i < NUM_PIXELS; i++) {

    pixels.setPixelColor(
      i,
      pixels.Color(r, g, b)
    );
  }

  pixels.show();
}

// ---------------- LIGHT MODES ----------------

void updateNeoPixel() {

  // DIM BLUE

  if(lightMode == 0) {

    setNeoPixel(0, 0, 50);
  }

  // WARM YELLOW

  else if(lightMode == 1) {

    setNeoPixel(255, 120, 0);
  }

  // BRIGHT WHITE

  else if(lightMode == 2) {

    setNeoPixel(255, 255, 255);
  }

  // OFF

  else {

    setNeoPixel(0, 0, 0);
  }
}

// ---------------- ALERT FLASH ----------------

void flashRed() {

  setNeoPixel(255, 0, 0);

  delay(200);

  setNeoPixel(0, 0, 0);

  delay(200);
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  // ---------------- PIN MODES ----------------

  pinMode(RELAY_LIGHT, OUTPUT);

  pinMode(RELAY_FAN, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  pinMode(LED_LDR, OUTPUT);

  // ---------------- RELAYS OFF ----------------

  digitalWrite(RELAY_LIGHT, HIGH);

  digitalWrite(RELAY_FAN, HIGH);

  digitalWrite(BUZZER, LOW);

  // ---------------- SERVO SETUP ----------------

  doorServo.attach(SERVO_DOOR);

  windowServo.attach(SERVO_WINDOW);

  // INITIAL POSITIONS

  doorServo.write(0);

  windowServo.write(0);

  // ---------------- RFID ----------------

  SPI.begin();

  rfid.PCD_Init();

  // ---------------- DHT ----------------

  dht.begin();

  // ---------------- NEOPIXEL ----------------

  pixels.begin();

  pixels.clear();

  pixels.show();

  delay(2000);

  // ---------------- WIFI STABILITY ----------------

  WiFi.setSleep(false);

  // ---------------- BLYNK ----------------

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("SMART HOME SYSTEM STARTED");
}

// ---------------- LOOP ----------------

void loop() {

  Blynk.run();

  bool alert = false;

  // ---------------- SENSOR VALUES ----------------

  int ldrValue  = analogRead(LDR_PIN);

  int gasValue  = analogRead(MQ2_PIN);

  int rainValue = analogRead(RAIN_PIN);

  float temp = dht.readTemperature();

  float hum  = dht.readHumidity();

  // ---------------- DEBUG VALUES ----------------

  Serial.print("LDR: ");
  Serial.println(ldrValue);

  Serial.print("MQ2 GAS: ");
  Serial.println(gasValue);

  Serial.print("RAIN: ");
  Serial.println(rainValue);

  Serial.print("TEMP: ");
  Serial.println(temp);

  Serial.print("HUM: ");
  Serial.println(hum);

  Serial.println("---------------------");

  // ---------------- LDR AUTO LIGHT ----------------

  if (ldrValue > ldrThreshold) {

    digitalWrite(LED_LDR, HIGH);

    Blynk.virtualWrite(V2, "DARK");
  }

  else {

    digitalWrite(LED_LDR, LOW);

    Blynk.virtualWrite(V2, "BRIGHT");
  }

  // ---------------- MQ2 GAS SENSOR ----------------

  if (gasValue > gasThreshold) {

    alert = true;

    Serial.println("GAS ALERT");

    Blynk.virtualWrite(V4, "GAS ALERT");

    Blynk.logEvent(
      "gas_alert",
      "Warning! Gas Leakage Detected"
    );
  }

  // ---------------- RAIN SENSOR ----------------

  if (rainValue < rainThreshold) {

    Serial.println("RAIN DETECTED");

    Blynk.virtualWrite(V5, "RAIN DETECTED");

    Blynk.logEvent(
      "rain_alert",
      "Rain Detected! Window Closed Automatically"
    );

    // CLOSE WINDOW

    windowServo.write(90);

    alert = true;
  }

  else {

    // OPEN WINDOW

    windowServo.write(0);
  }

  // ---------------- DHT22 ----------------

  if (!isnan(temp) && !isnan(hum)) {

    Blynk.virtualWrite(V6, temp);

    Blynk.virtualWrite(V7, hum);

    if (temp > tempThreshold ||
        hum > humThreshold) {

      alert = true;

      Serial.println("TEMP/HUM ALERT");

      Blynk.virtualWrite(V8, "TEMP/HUM ALERT");

      Blynk.logEvent(
        "temp_alert",
        "High Temperature or Humidity Detected"
      );
    }
  }

  // ---------------- RFID ----------------

  if (rfid.PICC_IsNewCardPresent() &&
      rfid.PICC_ReadCardSerial()) {

    bool authorized = false;

    if (matchUID(rfid.uid.uidByte, tag1) ||
        matchUID(rfid.uid.uidByte, tag2) ||
        matchUID(rfid.uid.uidByte, tag3) ||
        matchUID(rfid.uid.uidByte, tag4)) {

      authorized = true;
    }

    // -------- AUTHORIZED --------

    if (authorized) {

      Serial.println("AUTHORIZED ACCESS");

      Blynk.virtualWrite(V9, "AUTHORIZED");

      // OPEN DOOR

      for (int i = 0; i <= 90; i++) {

        doorServo.write(i);

        delay(15);
      }

      // KEEP OPEN FOR 3 SECONDS

      delay(3000);

      // CLOSE DOOR

      for (int i = 90; i >= 0; i--) {

        doorServo.write(i);

        delay(15);
      }
    }

    // -------- ACCESS DENIED --------

    else {

      Serial.println("ACCESS DENIED");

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

  // ---------------- LOOP DELAY ----------------

  delay(2000);
}