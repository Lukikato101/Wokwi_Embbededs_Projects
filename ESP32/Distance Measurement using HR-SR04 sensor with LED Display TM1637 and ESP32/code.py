#include <TM1637Display.h>

#define CLK 18
#define DIO 19

TM1637Display display(CLK, DIO);

#define TRIG_PIN 27
#define ECHO_PIN 26

void setup() {

  // dijalankan sekali saat board menyala
  Serial.begin(115200);
  Serial.println("Serial Working");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  display.setBrightness(7);
  display.clear();
}

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return -1;

  float distance = (duration * 0.0343) / 2;

  return distance;
}

void loop() {

  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance < 0) {

    display.showNumberDecEx(0, 0b01000000, true);

  } else if (distance < 1000) {

    display.showNumberDec((int)distance, false);

  } else {

    display.showNumberDecEx(0, 0b01000000, false);

  }

  delay(200);
}