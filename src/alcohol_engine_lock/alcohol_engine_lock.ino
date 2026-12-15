// Real-Time Alcohol Detection and Engine Locking System
// Arduino UNO + MQ-3 + SIM900A GSM + NEO-6M GPS + 16x2 LCD
// Original code from the 2022-23 BSc final-year project, with phone numbers replaced by placeholders.

#include <SoftwareSerial.h>
#include <TinyGPS++.h>
#include <LiquidCrystal.h>

SoftwareSerial Gsm(8, 9);              // GSM module (RX, TX)
SoftwareSerial gpsSerial(0, 1);        // GPS module (RX, TX)
TinyGPSPlus gps;                       // GPS parser object

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

#define motor  10                      // DC motor (stands in for the engine)
#define buzzer 13
#define led    7

// Emergency contacts: replace with your own numbers (international format)
String number1 = "+910000000001";
String number2 = "+910000000002";
String number3 = "+910000000003";

int value;                             // raw MQ-3 reading (0-1023)
int a = 400;                           // alcohol threshold

void setup() {
  pinMode(motor, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("   Welcome to   ");
  lcd.setCursor(0, 1);
  lcd.print("Alcohol Alrt Sys");
  Gsm.begin(9600);
  gpsSerial.begin(9600);
  delay(6000);
  lcd.clear();
}

void loop() {
  value = analogRead(A0);              // read MQ-3 sensor
  lcd.setCursor(0, 0);
  lcd.print("value of alcohol");
  lcd.setCursor(0, 1);
  lcd.print(value);
  delay(100);

  digitalWrite(motor, HIGH);           // engine allowed to run
  digitalWrite(buzzer, LOW);
  digitalWrite(led, LOW);

  if (value > a) {
    SendMessage();
  }
}

void sendLocationSMS(const String &number) {
  Gsm.println("AT+CMGF=1");            // text mode
  delay(200);
  Gsm.println("AT+CMGS=\"" + number + "\"\r");
  delay(200);
  Gsm.print("http://maps.google.com/maps?q=loc:");
  Gsm.print(gps.location.lat(), 6);
  Gsm.print(",");
  Gsm.print(gps.location.lng(), 6);
  delay(100);
  Gsm.println((char)26);               // Ctrl+Z sends the SMS
  delay(300);
}

void SendMessage() {
  digitalWrite(motor, LOW);            // lock the engine
  digitalWrite(buzzer, HIGH);
  boolean newData = false;

  for (unsigned long start = millis(); millis() - start < 2000;) {
    while (gpsSerial.available() > 0) {
      if (gps.encode(gpsSerial.read())) newData = true;
    }
  }

  if (newData) {
    Serial.print("Latitude= ");
    Serial.print(gps.location.lat(), 6);
    Serial.print(" Longitude= ");
    Serial.println(gps.location.lng(), 6);
    newData = false;
    delay(300);

    sendLocationSMS(number1);
    Serial.println("GPS Location SMS Sent Successfully.");
    sendLocationSMS(number2);
    sendLocationSMS(number3);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sending ... ");
    lcd.setCursor(0, 1);
    lcd.print("Your Location");
    delay(5000);
    lcd.clear();
    delay(200);
    digitalWrite(buzzer, LOW);

    while (1) {                        // stay locked: flash LED, beep, show warning
      digitalWrite(led, HIGH);
      delay(500);
      digitalWrite(led, LOW);
      digitalWrite(buzzer, HIGH);
      delay(500);
      digitalWrite(buzzer, LOW);
      lcd.setCursor(0, 0);
      lcd.print("  High Alcohol  ");
      lcd.setCursor(0, 1);
      lcd.print(" Engine  Locked ");
    }
  }
}
