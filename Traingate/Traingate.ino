#include <Servo.h>

// Servo objects
Servo servoLeft;
Servo servoRight;

// Servo pins
const int servoLeftPin = 6;
const int servoRightPin = 7;

// Ultrasonic sensor pins
const int trig1 = 2;
const int echo1 = 3;

const int trig2 = 4;
const int echo2 = 5;

// Detection threshold (in cm)
const int detectionDistance = 20;

// Timing
const int smoothDelay = 15;  // milliseconds between servo steps
const int servoOpenAngle = 0;
const int servoCloseAngle = 90;

bool gateClosed = false;

void setup() {
  Serial.begin(9600);

  // Initialize servo pins
  servoLeft.attach(servoLeftPin);
  servoRight.attach(servoRightPin);

  // Set ultrasonic pins
  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);

  // Start with gate open
  openGateSmoothly();
}

void loop() {
  long distance1 = getDistance(trig1, echo1);
  long distance2 = getDistance(trig2, echo2);

  Serial.print("Sensor 1: ");
  Serial.print(distance1);
  Serial.print(" cm, Sensor 2: ");
  Serial.println(distance2);

  // Check if train is detected on either side
  if (distance1 < detectionDistance || distance2 < detectionDistance) {
    if (!gateClosed) {
      closeGateSmoothly();
      gateClosed = true;
    }
  } else {
    if (gateClosed) {
      openGateSmoothly();
      gateClosed = false;
    }
  }

  delay(200); // Small delay to reduce CPU load
}

// Function to get distance from ultrasonic sensor
long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 20000); // timeout 20ms
  long distance = duration * 0.034 / 2; // cm

  if (distance == 0 || distance > 400) return 400; // invalid reading
  return distance;
}

// Smoothly close the gate
void closeGateSmoothly() {
  for (int pos = servoOpenAngle; pos <= servoCloseAngle; pos++) {
    servoLeft.write(pos);
    servoRight.write(180 - pos);
    delay(smoothDelay);
  }
  Serial.println("Gate Closed");
}

// Smoothly open the gate
void openGateSmoothly() {
  for (int pos = servoCloseAngle; pos >= servoOpenAngle; pos--) {
    servoLeft.write(pos);
    servoRight.write(180 - pos);
    delay(smoothDelay);
  }
  Serial.println("Gate Opened");
}
