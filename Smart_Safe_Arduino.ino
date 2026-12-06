#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

const int SS_PIN = 10;
const int RST_PIN = 9;
const int RED_LED = 3;
const int GREEN_LED = 4;
const int StartButton = 5;
bool RfidFlag = false;
bool OpenFlag = false;
bool ButtonFlag = false;
unsigned long Undrebezg = 0;
unsigned long LastTime = 0;
int CardNumber[4] = {0x41, 0x2B, 0xEC, 0x6E};

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 rfid(SS_PIN,RST_PIN);
Servo servo;

void setup() {
servo.attach(2);
servo.write(0);
lcd.begin();
lcd.backlight();
lcd.clear();
SPI.begin();
rfid.PCD_Init();
pinMode(RED_LED,OUTPUT);
pinMode(GREEN_LED,OUTPUT);
pinMode(StartButton, INPUT_PULLUP);
lcd.setCursor(0,0);
lcd.print("System ready");
digitalWrite(RED_LED,HIGH);
digitalWrite(GREEN_LED,LOW);
}

void CheckCard() {
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
  RfidFlag = true;
  
  for (int i = 0; i < 4; i++) {
  if (rfid.uid.uidByte[i] != CardNumber[i]) {
    RfidFlag = false;
   }
 }
  if (millis() - LastTime > 1000) {
  rfid.PICC_HaltA();
  LastTime = millis();
  }
 
   lcd.clear();
   lcd.setCursor(0,0);
  if (RfidFlag == true) {
    lcd.print("Correct card");
    lcd.setCursor(0,1);
    lcd.print("Press button");
  } else {
    lcd.print("Uncorrect card");
    lcd.setCursor(0,1);
    lcd.print("Access denied");
  }
 } 
}

void Button() {
  int but = digitalRead(StartButton);
 if (but == LOW && (millis() - Undrebezg > 200)) {
  Undrebezg = millis();
  ButtonFlag = true;
 }
}

void Safe() {
  if (ButtonFlag == true  && RfidFlag == true && OpenFlag == false) {
  servo.write(90);
  digitalWrite(RED_LED,HIGH);
  digitalWrite(GREEN_LED,HIGH);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Correct card");
  lcd.setCursor(0,1);
  lcd.print("Door is open");
  OpenFlag = true;
  Undrebezg = millis();
  }
 else if (OpenFlag == true && (millis() - Undrebezg > 3000)) {
  servo.write(0);
  digitalWrite(RED_LED,LOW);
  digitalWrite(GREEN_LED,LOW);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Door is closed");
  OpenFlag = false;
  ButtonFlag = false;
  RfidFlag = false;
 }
}



void loop() {
CheckCard();
Button();
Safe();  
}
