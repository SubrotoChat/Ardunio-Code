// === Pin Configuration ===
#define trigPin 9
#define echoPin 8

// Motor A (Left)
#define IN1 2
#define IN2 3
// Motor B (Right)
#define IN3 4
#define IN4 5

long duration;
int distance;

// === Functions ===

// Get distance from ultrasonic sensor
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 20000); // timeout at ~20ms (~3.4m)

  int d = duration * 0.034 / 2;

  if (d == 0) {
    d = 100;  // If sensor returns 0, treat as 100
  }
  return d;
}

// Motor controls
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void leftTurn() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void rightTurn() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// === Setup ===
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
}

// === Main Loop ===
void loop() {
  distance = getDistance();
  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 30) {  
    forward();  // No obstacle → move forward
  } else {
    stopCar();
    delay(200);

    backward(); // Go back a little
    delay(400);

    stopCar();
    delay(200);

    // Random turn left or right for smooth path change
    if (random(0, 2) == 0) {
      leftTurn();
    } else {
      rightTurn();
    }
    delay(500);

    stopCar();
    delay(200);
  }
}
