// Eye Close Alert System using IR sensor and buzzer

const int irSensorPin = 2;     // IR sensor digital output pin
const int buzzerPin = 3;       // Buzzer connected to digital pin

void setup() {
  pinMode(irSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Make sure buzzer is off at start
  Serial.begin(9600);           // For debugging
}

void loop() {
  int irState = digitalRead(irSensorPin);
  Serial.println(irState);     // Optional: Check sensor readings on Serial Monitor

  if (irState == HIGH) {
    // Eye is closed (skin detected) -> Alert
    digitalWrite(buzzerPin, HIGH);
  } else {
    // Eye is open (eyeball detected) -> No Alert
    digitalWrite(buzzerPin, LOW);
  }

  delay(100); // Small delay to reduce flickering
}
