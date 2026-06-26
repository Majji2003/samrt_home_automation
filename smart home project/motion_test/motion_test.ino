#define PIR_PIN 12   // PIR sensor output pin
#define LED_PIN 13   // LED pin

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH) {
    Serial.println("Motion Detected!");
    digitalWrite(LED_PIN, HIGH);  // Turn ON LED
  } else {
    Serial.println("No Motion");
    digitalWrite(LED_PIN, LOW);   // Turn OFF LED
  }

  delay(1000);  // small delay
}