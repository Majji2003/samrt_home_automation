#define RAIN_PIN 35

void setup() {
  Serial.begin(115200);
}

void loop() {
  int rainValue = analogRead(RAIN_PIN);
  Serial.print("Rain Value: ");
  Serial.println(rainValue);
  delay(500);
}