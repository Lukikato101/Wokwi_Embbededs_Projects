#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define TRIG_PIN 27
#define ECHO_PIN 26

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED not detected!");

    while (true);

  }

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("Ultrasonic Distance");

  display.display();

  delay(1000);
}

float getDistanceCM() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0)
    return -1;

  float distance = (duration * 0.0343) / 2.0;

  return distance;
}

void loop() {

  float distance = getDistanceCM();

  Serial.print("Distance: ");
  Serial.println(distance);

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);

  display.println("Ultrasonic Sensor");

  display.setTextSize(2);

  display.setCursor(0, 30);

  if (distance < 0) {

    display.println("No echo");

  } else {

    display.print(distance, 1);
    display.println(" cm");

  }

  display.display();

  delay(200);
}