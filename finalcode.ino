#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// RFID Pin Configuration
#define RST_PIN 9
#define SS_PIN 10

// Servo Pin
#define SERVO_PIN 6

// Create instances
MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo lockServo;

LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16x2 display
// Authorized RFID Tag UID (replace with your tag's UID)
byte authorizedUID[4] = {0xD3, 0xE7, 0x35, 0x1C};

// Lock positions
const int LOCKED_POS = 0;
const int UNLOCKED_POS = 120;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  lockServo.attach(SERVO_PIN);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  
  // Set initial lock position
  lockServo.write(LOCKED_POS);
  
  // Display welcome message
  //lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  DOOR LOCK");
  lcd.setCursor(0, 1);
  lcd.print(" Scan Your Tag");
  delay(2000);
}

void loop() {
  // Reset LCD message if no tag present
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  Scan RFID");
  lcd.setCursor(0, 1);
  lcd.print("    Tag...");
  
  // Look for new cards
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    delay(200);
    return;
  }
  
  // Show UID on serial monitor
  Serial.print("Door open: ");
  String tagUID = "D3:E7:35:1C";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    tagUID += String(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();
  
  // Check authorization
  boolean authorized = true;
  for (byte i = 0; i < 4; i++) {
    if (mfrc522.uid.uidByte[i] != authorizedUID[i]) {
      authorized = false;
      break;
    }
  }
  
  // Handle authorization result
  //lcd.clear();
  if (authorized) {
    // Access granted
    lcd.setCursor(0, 0);
    lcd.print(" ACCESS GRANTED!");
    lcd.setCursor(0,1);
    lcd.print("Door Unlocked");
    unlockDoor();
    delay(3000); // Door remains unlocked for 3 seconds
    lockDoor();
  } else {
    // Access denied
    lcd.setCursor(0, 0);
    lcd.print(" ACCESS DENIED!");
    lcd.setCursor(0, 1);
    lcd.print(" Invalid Tag!");
    delay(2000);
  }
  
  // Halt PICC
  mfrc522.PICC_HaltA();
}

void unlockDoor() {
  lockServo.write(UNLOCKED_POS);
  //lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Granted");
  lcd.setCursor(0,1);
  lcd.print("  DOOR UNLOCKED");
  Serial.println("Door unlocked");
}

void lockDoor() {
  lockServo.write(LOCKED_POS);
  //lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("   DOOR LOCKED");
  lcd.setCursor(0,1);
  lcd.print("scan tag again");
  Serial.println("Door locked");
}