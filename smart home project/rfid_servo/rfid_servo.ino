#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>

#define SS_PIN 5
#define RST_PIN 22
#define SERVO_PIN 13

MFRC522 rfid(SS_PIN, RST_PIN);
Servo myServo;

// 👉 First run: keep empty, we will print UID
String authorizedUID = "majji";

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  myServo.attach(SERVO_PIN);
  myServo.write(0); // Locked position

  Serial.println("Scan your RFID card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += " ";
  }

  uid.toUpperCase();

  Serial.print("UID: ");
  Serial.println(uid);

  if (uid == authorizedUID) {
    Serial.println("Access Granted ✅");
    myServo.write(90);
    delay(3000);
    myServo.write(0);
  } else {
    Serial.println("Access Denied ❌");
  }

  delay(1000);
}