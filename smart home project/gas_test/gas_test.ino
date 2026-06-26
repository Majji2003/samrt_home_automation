int gasPin = 34;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int gasValue = analogRead(gasPin);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  delay(1000);
}