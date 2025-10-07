// Simple Programmable Car using L298N and Arduino
// Pins: IN1, IN2 (Left Motor) | IN3, IN4 (Right Motor)

const int IN1 = 2;  
const int IN2 = 3;  
const int IN3 = 4;  
const int IN4 = 5;  

void setup() {
  // Set all pins as OUTPUT
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Start stopped
  stopCar();
}

void loop() {
  // Example program sequence:
  forward(); delay(2000);   // Move forward 2s
  stopCar(); delay(500);

  backward(); delay(2000);  // Move backward 2s
  stopCar(); delay(500);

  turnLeft(); delay(1000);  // Turn left 1s
  stopCar(); delay(500);

  turnRight(); delay(1000); // Turn right 1s
  stopCar(); delay(1000);
}

// -------- Car Movement Functions --------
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

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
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
