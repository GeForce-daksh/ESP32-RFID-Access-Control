
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 5
#define RST_PIN 4

#define GREEN_LED 25
#define RED_LED 26
#define BUZZER 27

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Only authorized keychain
byte keyUID[] = {0x00, 0x51, 0x5B, 0x62};

void setup() {
  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  SPI.begin(18, 19, 23, SS_PIN);
  rfid.PCD_Init();

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("RFID ACCESS");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");

  delay(2000);

  lcd.clear();
  lcd.print("Scan Your Card");
}

void loop() {

  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("UID: ");

  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.printf("%02X ", rfid.uid.uidByte[i]);
  }
  Serial.println();

  bool authorized = false;

  if (rfid.uid.size == 4 &&
      memcmp(rfid.uid.uidByte, keyUID, 4) == 0) {
    authorized = true;
  }

  lcd.clear();

  if (authorized) {
    Serial.println("ACCESS GRANTED");

    lcd.setCursor(0, 0);
    lcd.print("ACCESS GRANTED");
    lcd.setCursor(0, 1);
    lcd.print("Welcome");

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    tone(BUZZER, 2000, 150);

  } else {
    Serial.println("ACCESS DENIED");

    lcd.setCursor(0, 0);
    lcd.print("ACCESS DENIED");
    lcd.setCursor(0, 1);
    lcd.print("Invalid Card!");

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    tone(BUZZER, 500, 700);
  }

  delay(1500);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  noTone(BUZZER);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  lcd.clear();
  lcd.print("Scan Your Card");

  delay(300);
}
