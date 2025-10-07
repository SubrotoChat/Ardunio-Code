// Pin assignments for LEDs
const int redLED1 = 2;   // Red LED for Road 1
const int greenLED1 = 3; // Green LED for Road 1
const int redLED2 = 4;   // Red LED for Road 2
const int greenLED2 = 5; // Green LED for Road 2

// Pin assignments for Ultrasonic Sensors
const int trigPin1 = 6;  // Trigger pin for Road 1 sensor
const int echoPin1 = 7;  // Echo pin for Road 1 sensor
const int trigPin2 = 8;  // Trigger pin for Road 2 sensor
const int echoPin2 = 9;  // Echo pin for Road 2 sensor

// Variables for distance calculation
long duration1, duration2;
int distance1, distance2;

void setup() {
  // Set LED pins as outputs
  pinMode(redLED1, OUTPUT);
  pinMode(greenLED1, OUTPUT);
  pinMode(redLED2, OUTPUT);
  pinMode(greenLED2, OUTPUT);
  
  // Set Ultrasonic sensor pins
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  
  // Initialize LEDs to green (both roads open)
  digitalWrite(greenLED1, HIGH);
  digitalWrite(redLED1, LOW);
  digitalWrite(greenLED2, HIGH);
  digitalWrite(redLED2, LOW);
  
  Serial.begin(9600); // For debugging
}

void loop() {
  // Get the distance for both sensors
  distance1 = getDistance(trigPin1, echoPin1);
  distance2 = getDistance(trigPin2, echoPin2);

  // Print distances for debugging
  Serial.print("Road 1 Distance: ");
  Serial.print(distance1);
  Serial.print(" cm, Road 2 Distance: ");
  Serial.println(distance2);

  // Traffic light control logic
  if (distance1 < 20) {  // Vehicle detected on Road 1
    // Set Road 1 red, Road 2 green
    digitalWrite(redLED1, HIGH);
    digitalWrite(greenLED1, LOW);
    digitalWrite(redLED2, LOW);
    digitalWrite(greenLED2, HIGH);
    delay(5000);  // Wait for 5 seconds
  } 
  else if (distance2 < 20) {  // Vehicle detected on Road 2
    // Set Road 1 green, Road 2 red
    digitalWrite(redLED1, LOW);
    digitalWrite(greenLED1, HIGH);
    digitalWrite(redLED2, HIGH);
    digitalWrite(greenLED2, LOW);
    delay(5000);  // Wait for 5 seconds
  } 
  else { // No vehicle detected on either road
    // Both roads green
    digitalWrite(redLED1, LOW);
    digitalWrite(greenLED1, HIGH);
    digitalWrite(redLED2, LOW);
    digitalWrite(greenLED2, HIGH);
  }

  delay(100);  // Small delay for sensor reading stability
}

// Function to get distance from ultrasonic sensor
int getDistance(int trigPin, int echoPin) {
  // Send a pulse to the trigger pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure the pulse width on the echo pin
  duration1 = pulseIn(echoPin, HIGH);

  // Calculate distance (in cm)
  int distance = duration1 * 0.034 / 2;
  return distance;
}
