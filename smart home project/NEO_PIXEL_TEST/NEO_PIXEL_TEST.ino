#define BLYNK_TEMPLATE_ID "TMPL3yw8pEthK"
#define BLYNK_TEMPLATE_NAME "ESP32 SMART HOME"
#define BLYNK_AUTH_TOKEN "-aOW_3rUEmdYwEW-dmxAs5_IQp-ncRWC"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Adafruit_NeoPixel.h>

char ssid[] = "VSM";
char pass[] = "VamsiSai@1234";

#define LED_PIN 4
#define NUMPIXELS 8

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

int mode = 3; // start with OFF

void setup() {
  Serial.begin(115200);

  pixels.begin();
  pixels.clear();
  pixels.show();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// Blynk control
BLYNK_WRITE(V10) {
  mode = param.asInt();
  updateLights();
}

void updateLights() {

  if (mode == 0) {
    for (int i = 0; i < NUMPIXELS; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 50));
    }
  }

  else if (mode == 1) {
    for (int i = 0; i < NUMPIXELS; i++) {
      pixels.setPixelColor(i, pixels.Color(255, 150, 50));
    }
  }

  else if (mode == 2) {
    for (int i = 0; i < NUMPIXELS; i++) {
      pixels.setPixelColor(i, pixels.Color(255, 255, 255));
    }
  }

  else if (mode == 3) {
    pixels.clear(); // OFF
  }

  pixels.show();
}

void loop() {
  Blynk.run();
}