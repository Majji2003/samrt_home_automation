#include <SPI.h>
#include <MFRC522.h>

// RC522 Pins
#define SS_PIN   5
#define RST_PIN  4

// RFID Object
MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("Starting RFID...");

  // SPI START WITH EXPLICIT PINS
  SPI.begin(18, 19, 23, 5);

  // RFID INIT
  rfid.PCD_Init();

  Serial.println("RFID Ready - Scan Card");
}

void loop() {

  // Detect Card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  // Read Card
  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  Serial.print("UID: ");

  String tag = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      Serial.print("0");
      tag += "0";
    }

    Serial.print(rfid.uid.uidByte[i], HEX);

    tag += String(rfid.uid.uidByte[i], HEX);
  }

  Serial.println();

  tag.toLowerCase();

  Serial.print("Full UID: ");
  Serial.println(tag);

  rfid.PICC_HaltA();

  rfid.PCD_StopCrypto1();

  delay(1000);
}