#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>



#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

void sendSensor() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (!isnan(temp) && !isnan(hum)) {
    Serial.print("Temp: "); Serial.println(temp);
    Serial.print("Humidity: "); Serial.println(hum);

    Blynk.virtualWrite(V0, temp);
    Blynk.virtualWrite(V1, hum);

    // For chart
    Blynk.virtualWrite(V2, temp);
    Blynk.virtualWrite(V3, hum);
  } else {
    Serial.println("Failed to read from DHT22!");
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, sendSensor); // every 2 sec
}

void loop() {
  Blynk.run();
  timer.run();
}