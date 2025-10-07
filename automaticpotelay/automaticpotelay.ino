#include <Servo.h>

// Define pins
#define irSensor A0
#define trigPin 9
#define echoPin 10

#define leftMotor1 2
#define leftMotor2 3
#define rightMotor1 4
#define rightMotor2 5

#define waterPump 7
#define servoPin 6

Servo markerServo;

// === Function to read ultrasonic distance ===
long readUltrasonicDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  if (duration == 0) return 100; // If no echo, assume safe distance
  return duration * 0.034 / 2;   // cm
}

// === Movement Functions ===
void moveForward() {
  digitalWrite(leftMotor1, HIGH);
  digitalWrite(leftMotor2, LOW);
  digitalWrite(rightMotor1, HIGH);
  digitalWrite(rightMotor2, LOW);
}

void moveBackward() {
  digitalWrite(leftMotor1, LOW);
  digitalWrite(leftMotor2, HIGH);
  digitalWrite(rightMotor1, LOW);
  digitalWrite(rightMotor2, HIGH);
}

void turnLeft() {
  digitalWrite(leftMotor1, LOW);
  digitalWrite(leftMotor2, HIGH);
  digitalWrite(rightMotor1, HIGH);
  digitalWrite(rightMotor2, LOW);
}

void turnRight() {
  digitalWrite(leftMotor1, HIGH);
  digitalWrite(leftMotor2, LOW);
  digitalWrite(rightMotor1, LOW);
  digitalWrite(rightMotor2, HIGH);
}

void stopMotors() {
  digitalWrite(leftMotor1, LOW);
  digitalWrite(leftMotor2, LOW);
  digitalWrite(rightMotor1, LOW);
  digitalWrite(rightMotor2, LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(irSensor, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(leftMotor1, OUTPUT);
  pinMode(leftMotor2, OUTPUT);
  pinMode(rightMotor1, OUTPUT);
  pinMode(rightMotor2, OUTPUT);

  pinMode(waterPump, OUTPUT);
  digitalWrite(waterPump, LOW); // Pump OFF initially

  markerServo.attach(servoPin);
  markerServo.write(0); // Servo at 0 initially
}

void loop() {
  int irValue = analogRead(irSensor);
  long distance = readUltrasonicDistance();

  Serial.print("IR: ");
  Serial.print(irValue);
  Serial.print("  Distance: ");
  Serial.println(distance);

  // === Check for pothole with IR sensor ===
  if (irValue < 300) { // Threshold (adjust based on testing)
    stopMotors();
    delay(600);

    // Mark pothole using servo
    markerServo.write(98);
    delay(1000);
    markerServo.write(0);

    // Activate pump
    digitalWrite(waterPump, HIGH);
    delay(2500);
    digitalWrite(waterPump, LOW);
  }
  // === Obstacle avoidance with ultrasonic ===
  else if (distance < 20) { // Obstacle too close
    stopMotors();
    delay(500);
    moveBackward();
    delay(800);
    stopMotors();
    delay(300);
    turnRight();
    delay(700);
  }
  else {
    moveForward();
  }

  delay(100);
}
