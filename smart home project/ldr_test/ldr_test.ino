const int ldrPin = 15;
const int ledPin = 2;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int ldrValue = analogRead(ldrPin);

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  // Adjust threshold based on your room
  if (ldrValue > 500) {
    digitalWrite(ledPin, HIGH);  // Dark → LED ON
    Serial.println("Dark → LED ON");
  } else {
    digitalWrite(ledPin, LOW);   // Light → LED OFF
    Serial.println("Light → LED OFF");
  }

  delay(100);
}