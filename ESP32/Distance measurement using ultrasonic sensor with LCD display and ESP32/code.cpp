#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG_PIN 27
#define ECHO_PIN 26

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Distance Monitor");

  delay(2000);
  lcd.clear();
}

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float distance = (duration * 0.0343) / 2.0;

  return distance;
}

void loop() {

  float distance = getDistance();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Distance Monitor");

  lcd.setCursor(0, 1);

  if (distance < 0) {

    lcd.print("No Echo");

  } else {

    lcd.print("Distance:");
    lcd.print(distance, 1);
    lcd.print("cm");

  }

  Serial.println(distance);

  delay(300);
}