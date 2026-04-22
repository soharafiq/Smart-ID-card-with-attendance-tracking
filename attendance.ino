#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9
#define LED_PIN 7
#define BUZZER_PIN 8

MFRC522 mfrc522(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // if LCD doesn't work, change 0x27 to 0x3F

String card1 = "53A43729";
String card2 = "CCEFFF3";
String card3 = "9199FB3";
String card4 = "3CE9FA3";

void beepAndBlink() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

void showMessage(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  showMessage("Scan Card", "");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  String content = "";

  for (byte i = 0; i < mfrc522.uid.size; i++) {
    content += String(mfrc522.uid.uidByte[i], HEX);
  }

  content.toUpperCase();
  Serial.println(content);

  if (content == card1) {
    showMessage("Spoorthy", "Attendance OK");
    beepAndBlink();
  }
  else if (content == card2) {
    showMessage("Soha", "Attendance OK");
    beepAndBlink();
  }
  else if (content == card3) {
    showMessage("Shristi", "Attendance OK");
    beepAndBlink();
  }
  else if (content == card4) {
    showMessage("Teddy", "Attendance OK");
    beepAndBlink();
  }
  else {
    showMessage("Invalid Card", "");
  }

  delay(2000);
  showMessage("Scan Card", "");

  mfrc522.PICC_HaltA();
}
