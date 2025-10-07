// ===== Line Follower Robot (5 IR Sensor + 2 Motor) =====

// Motor driver pins
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11

// IR sensor pins
#define S1 2
#define S2 3
#define S3 4
#define S4 5
#define S5 6

void setup() {
  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // IR sensor pins
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  Serial.begin(9600);
}

void loop() {
  // Read sensor values (0 = black, 1 = white)
  int s1 = digitalRead(S1);
  int s2 = digitalRead(S2);
  int s3 = digitalRead(S3);
  int s4 = digitalRead(S4);
  int s5 = digitalRead(S5);

  Serial.print(s1);
  Serial.print(" ");
  Serial.print(s2);
  Serial.print(" ");
  Serial.print(s3);
  Serial.print(" ");
  Serial.print(s4);
  Serial.print(" ");
  Serial.println(s5);

  // ===== Movement Logic =====
  
  // Case 1: Center on line
  if ((s2 == 0 && s3 == 0 && s4 == 0) || (s3 == 0)) {
    moveForward();
  }
  // Case 2: Slight Left
  else if (s1 == 0 || s2 == 0) {
    turnLeft();
  }
  // Case 3: Slight Right
  else if (s4 == 0 || s5 == 0) {
    turnRight();
  }
  // Case 4: Lost line (All white)
  else {
    stopCar();
  }

  delay(10);
}

// ===== Movement Functions =====
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
