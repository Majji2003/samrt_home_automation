#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN);

// Paste EXACT values from Serial Monitor
String tag1 = "8681f705";
String tag2 = "d4ba3e06";

void setup() 
{
  Serial.begin(115200);
  SPI.begin(18, 19, 23, SS_PIN);
  rfid.PCD_Init();

  Serial.println("Scan RFID Tag...");
}

void loop() 
{
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String currentTag = "";

  for (byte i = 0; i < rfid.uid.size; i++) 
  {
    if (rfid.uid.uidByte[i] < 0x10) currentTag += "0";
    currentTag += String(rfid.uid.uidByte[i], HEX);
  }

  currentTag.toLowerCase(); // 🔥 IMPORTANT

  Serial.print("Scanned UID: ");
  Serial.println(currentTag);

  if (currentTag == tag1) 
  {
    Serial.println("Vamsi - Access Granted ✅");
  }
  else if (currentTag == tag2) 
  {
    Serial.println("loki bhai  - Access Granted ✅");
  }
  else 
  {
    Serial.println("Access Denied ❌");
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(1000);
}