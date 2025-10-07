#include <WiFi.h>
#include <esp_now.h>

// === Pins ===
#define TRIG_PIN 5
#define ECHO_PIN 18
#define MQ3_PIN 34

// === Thresholds ===
#define SAFE_DISTANCE 20
#define ALCOHOL_LIMIT 1100

// === Data Structure ===
typedef struct struct_message {
  float distance;
  int alcohol;
  bool safe;
} struct_message;

struct_message dataToSend;

// Receiver MAC Address (ESP32 #2)
uint8_t receiverAddress[] = {0x38, 0x18, 0x2B, 0x2E, 0xFC, 0x50};  // <-- CHANGE THIS!

// ✅ UPDATED CALLBACK (for new ESP-NOW version)
void onDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MQ3_PIN, INPUT);

  // Initialize WiFi in STA mode
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed!");
    return;
  }

  // ✅ Register new callback
  esp_now_register_send_cb(onDataSent);

  // Register peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  float distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  float distance = getDistance();
  int alcohol = analogRead(MQ3_PIN);

  bool isSafe = (distance < SAFE_DISTANCE && alcohol < ALCOHOL_LIMIT);

  dataToSend.distance = distance;
  dataToSend.alcohol = alcohol;
  dataToSend.safe = isSafe;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm, Alcohol: ");
  Serial.print(alcohol);
  Serial.print(" -> Safe: ");
  Serial.println(isSafe ? "YES" : "NO");

  esp_now_send(receiverAddress, (uint8_t *)&dataToSend, sizeof(dataToSend));

  delay(1000);
}
