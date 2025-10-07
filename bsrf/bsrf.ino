// Arduino program: Ultrasonic + Relay + Buzzer
// Relay is Active LOW (LOW = ON, HIGH = OFF)

const int trigPin = 8;
const int echoPin = 9;
const int relayPin = 7;   // Relay connected to buzzer

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(relayPin, OUTPUT);

  // Make sure relay is OFF initially (active LOW)
  digitalWrite(relayPin, HIGH);

  Serial.begin(9600);
}

void loop() {
  digitalWrite(relayPin, LOW);
  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read echo
  duration = pulseIn(echoPin, HIGH, 20000UL); // 20ms timeout (~3.4m)

  // Convert to distance in cm
  distance = duration * 0.034 / 2;

  // Handle case when distance = 0
  // if (distance == 0) {
  //   distance = 100;
  // }

  // Print distance
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Control relay (active LOW)
  if (distance < 20) {          // threshold = 20 cm
    digitalWrite(relayPin, LOW);  // Relay ON → Buzzer ON
  } else {
    digitalWrite(relayPin, HIGH); // Relay OFF → Buzzer OFF
  }

  delay(200); // Small delay for stability
}
