#include <WiFi.h>
#include <esp_now.h>

// === Motor Pins ===
#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 12

// === Data Structure (same as sender) ===
typedef struct struct_message {
  float distance;
  int alcohol;
  bool safe;
} struct_message;

struct_message receivedData;

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// === UPDATED CALLBACK for ESP-IDF v5.x ===
void onDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&receivedData, incomingData, sizeof(receivedData));
  
  Serial.print("Distance: ");
  Serial.print(receivedData.distance);
  Serial.print(" cm, Alcohol: ");
  Serial.print(receivedData.alcohol);
  Serial.print(", Safe: ");
  Serial.println(receivedData.safe ? "YES" : "NO");

  if (receivedData.safe) {
    moveForward();
  } else {
    stopMotor();
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopMotor();

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed!");
    return;
  }

  // ✅ Register callback (new signature)
  esp_now_register_recv_cb(onDataRecv);
}

void loop() {
  // Optional safety
  delay(1000);
}
