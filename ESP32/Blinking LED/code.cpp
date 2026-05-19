const int LED1 = 26;

void setup() {

  Serial.begin(115200);

  pinMode(LED1, OUTPUT);

  Serial.println("System Started");
}

void loop() {

  digitalWrite(LED1, HIGH);
  Serial.println("LED ON");

  delay(1000);

  digitalWrite(LED1, LOW);
  Serial.println("LED OFF");

  delay(1000);
}