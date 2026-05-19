#include <IRremote.h>

#define IR_PIN 14
#define LED_PIN 26

unsigned long ON_CODE  = 0x5DA2FF00;
unsigned long OFF_CODE = 0x1DE2FF00;

void setup() {

  Serial.begin(115200);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  Serial.println("IR LED Controller Ready...");
  Serial.println("Press any remote button to read its code...");
}

void loop() {

  if (IrReceiver.decode()) {

    unsigned long code = IrReceiver.decodedIRData.decodedRawData;

    Serial.print("Received: ");
    Serial.println(code, HEX);

    if (code == ON_CODE) {

      digitalWrite(LED_PIN, HIGH);

      Serial.println("LED TURNED ON");
    }

    if (code == OFF_CODE) {

      digitalWrite(LED_PIN, LOW);

      Serial.println("LED TURNED OFF");
    }

    IrReceiver.resume();
  }
}