#include "BluetoothSerial.h"

// ====== Create Bluetooth Object ======
BluetoothSerial SerialBT;

// ====== L298N Motor Driver Pins ======
#define ENA 25    // Enable pin for Left Motor
#define IN1 26    // Motor A Input 1
#define IN2 27    // Motor A Input 2
#define IN3 14    // Motor B Input 1
#define IN4 12    // Motor B Input 2
#define ENB 33    // Enable pin for Right Motor

// ====== Pump Control Pin ======
#define PUMP 32   // 5V Water Pump Relay/MOSFET

// ====== Status LED ======
#define STATUS_LED 2   // On-board LED (GPIO2)

// ====== Function Prototypes ======
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopCar();

void setup() {
  Serial.begin(115200);

  // ====== Setup Motor & Pump Pins ======
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(PUMP, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2,  LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4,  LOW);

  // Enable Motors (Full Speed)
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  // Initially Stop Everything
  stopCar();
  digitalWrite(PUMP, LOW);
  digitalWrite(STATUS_LED, LOW);

  // ====== Start Bluetooth ======
  SerialBT.begin("FireCar_ESP32");  // Bluetooth Device Name
  Serial.println("Bluetooth Started! Connect to 'FireCar_ESP32'");

  digitalWrite(STATUS_LED, HIGH); // LED ON when ready
}

void loop() {
  if (SerialBT.available()) {
    char command = SerialBT.read();
    Serial.print("Command Received: ");
    Serial.println(command);

    switch (command) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopCar(); break;
      case 'W': digitalWrite(PUMP, HIGH); break;  // Pump ON
      case 'w': digitalWrite(PUMP, LOW); break;   // Pump OFF
      default: stopCar(); break;
    }
  }
}

// ====== Motor Control Functions ======
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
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
