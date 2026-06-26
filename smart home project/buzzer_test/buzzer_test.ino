/*
 * ESP32 Relay & 12V Buzzer Control
 * Pin: GPIO 18 -> Relay IN
 * Logic: Active Low (LOW = Buzzer ON, HIGH = Buzzer OFF)
 */

const int relayPin = 23;

void setup() {
  // Initialize Serial Monitor for debugging
  Serial.begin(115200);
  delay(1000); 
  
  Serial.println("--- 12V Buzzer System Initializing ---");

  // Set the relay pin as an output
  pinMode(relayPin, OUTPUT);

  // Set initial state to OFF (HIGH) 
  // This prevents the buzzer from screaming the moment you plug it in
  digitalWrite(relayPin, HIGH);
  Serial.println("System Ready. Buzzer is currently OFF.");
}

void loop() {
  // 1. Turn the Buzzer ON
  Serial.println(">>> BUZZER ON (Sending LOW signal)");
  digitalWrite(relayPin, LOW); 
  delay(1000); // Sound for 1 second

  // 2. Turn the Buzzer OFF
  Serial.println(">>> BUZZER OFF (Sending HIGH signal)");
  digitalWrite(relayPin, HIGH); 
  delay(3000); // Wait for 3 seconds before next beep
}