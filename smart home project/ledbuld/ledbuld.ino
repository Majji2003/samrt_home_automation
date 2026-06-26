#define BLYNK_TEMPLATE_ID "TMPL3yw8pEthK"
#define BLYNK_TEMPLATE_NAME "ESP32 SMART HOME"
#define BLYNK_AUTH_TOKEN "-aOW_3rUEmdYwEW-dmxAs5_IQp-ncRWC"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Lokesh..!";
char pass[] = "25802580";

#define RELAY1 23

void setup() {
  Serial.begin(115200);

  pinMode(RELAY1, OUTPUT);
  digitalWrite(RELAY1, HIGH); // OFF

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

BLYNK_WRITE(V0) {
  int state = param.asInt();

  digitalWrite(RELAY1, state ? LOW : HIGH);
}

void loop() {
  Blynk.run();
}