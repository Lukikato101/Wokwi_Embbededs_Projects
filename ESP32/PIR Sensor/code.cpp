int IRSensor = 27;
int LED = 26;

void setup() {
  // dijalankan sekali saat board menyala
  Serial.begin(115200);
  Serial.println("Serial Working");

  pinMode(IRSensor, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {

  int IR1 = digitalRead(IRSensor);

  Serial.println(IR1);

  if (IR1 == 0) {

    digitalWrite(LED, HIGH);
    Serial.println("Motion Detected");
    delay(500);

  } else {

    digitalWrite(LED, LOW);
    Serial.println("Motion Ended");
    delay(500);

  }
}