// Define pins
const int flameSensorPin = 2;   // Flame sensor output pin
const int motorDriverPin = 8;   // Motor driver input pin (IN1/IN2 depending on connection)

void setup() {
  pinMode(flameSensorPin, INPUT);   // Flame sensor as input
  pinMode(motorDriverPin, OUTPUT);  // Motor driver control pin
  digitalWrite(motorDriverPin, LOW); // Motor OFF initially
  Serial.begin(9600);
}

void loop() {
  int flameState = digitalRead(flameSensorPin);

  if (flameState == LOW) {  
    // Some flame sensors give LOW when flame is detected
    digitalWrite(motorDriverPin, HIGH); // Turn ON motor
    Serial.println("🔥 Flame detected! Water motor ON");
  } 
  else {
    digitalWrite(motorDriverPin, LOW);  // Turn OFF motor
    Serial.println("✅ No flame, motor OFF");
  }

  delay(200); // Small delay for stability
}
