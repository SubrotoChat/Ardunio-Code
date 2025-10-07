#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// RFID pins
#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo doorLock;

// Define authorized UID (you will replace this with your own card UID)
String authorizedUID = "CE D1 C5 1"; // Example UID, change it later

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  doorLock.attach(6);

  // Lock door initially
  doorLock.write(0);  
  Serial.println("Place your RFID card to unlock...");
}

void loop() {
  // Look for a new card
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Read the UID
  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    uidString += String(mfrc522.uid.uidByte[i], HEX);
    if (i < mfrc522.uid.size - 1) uidString += " ";
  }

  uidString.toUpperCase();
  Serial.print("Card UID: ");
  Serial.println(uidString);

  // Check if UID matches
  if (uidString == authorizedUID) {
    Serial.println("Access Granted ✅");
    openDoor();
  } else {
    Serial.println("Access Denied ❌");
    delay(1000);
  }

  mfrc522.PICC_HaltA();
}

void openDoor() {
  doorLock.write(90); // Unlock position
  delay(3000);        // Wait 3 seconds
  doorLock.write(0);  // Lock again
  Serial.println("Door Locked 🔒");
}
