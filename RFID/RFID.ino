#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN); 
LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte validUIDs[][4] = {
  {0xAA, 0x10, 0x43, 0x02},
  {0x73, 0x51, 0x28, 0xFC},
  {0x12, 0x34, 0x56, 0x78},
  {0xAB, 0xCD, 0xEF, 0x12}
};

const char* studentNames[] = {
  "Anubhav umrao",
  "Vaibhav umrao",
  "Niteesh umrao",
  "Mayank umrao"
};

void setup() {
  Serial.begin(9600);
  SPI.begin(); 
  mfrc522.PCD_Init(); 
  lcd.init();
  lcd.backlight();
  lcd.setCursor(2, 0);
  lcd.print("Scan ID card");
  Serial.println("Ready to read RFID cards");
}

void loop() {
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    Serial.print("UID tag: ");
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      Serial.print("0x");
      if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
      Serial.print(mfrc522.uid.uidByte[i], HEX);
      if (i < mfrc522.uid.size - 1) Serial.print(", ");
    }
    Serial.println();

    int studentIndex = getStudentIndex(mfrc522.uid.uidByte);
    if (studentIndex != -1) {
      updateAttendance(studentIndex);
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("ID doesn't match");
      delay(2000);
    }

    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("Scan ID card");
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
  }
}

int getStudentIndex(byte* uid) {
  for (int i = 0; i < sizeof(validUIDs) / sizeof(validUIDs[0]); i++) {
    if (memcmp(uid, validUIDs[i], 4) == 0) {
      return i;
    }
  }
  return -1;
}

void updateAttendance(int studentIndex) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(studentNames[studentIndex]);
  lcd.setCursor(0, 1);
  lcd.print("~ Present");
  Serial.println(studentNames[studentIndex]);
  Serial.println("Present");
  delay(3000);
}