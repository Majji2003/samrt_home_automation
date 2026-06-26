const int relayPin = 23; 

void setup() {
  Serial.begin(115200);
  pinMode(relayPin, OUTPUT);
  Serial.println("Relay Test Starting...");
}

void loop() {
  Serial.println("Relay ON (Logic LOW)");
  digitalWrite(23, LOW); 
  delay(2000);
  
  Serial.println("Relay OFF (Logic HIGH)");
  digitalWrite(23, HIGH); 
  delay(2000);
}