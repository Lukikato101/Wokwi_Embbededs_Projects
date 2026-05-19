#include <IRremote.h>

#define IR_PIN 14

#define LED_PIN 26
#define LED_PIN1 17
#define LED_PIN2 19

unsigned long ON_CODE  = 0x5DA2FF00;
unsigned long OFF_CODE = 0x1DE2FF00;

unsigned long ON_CODE1  = 0xCF30FF00;
unsigned long OFF_CODE1 = 0xE718FF00;

unsigned long ON_CODE2  = 0x857AFF00;
unsigned long OFF_CODE2 = 0xEF10FF00;

unsigned long OFF_ALL = 0x57A8FF00;

void setup() {

  Serial.begin(115200);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  pinMode(LED_PIN, OUTPUT);
  pinMode(LED_PIN1, OUTPUT);
  pinMode(LED_PIN2, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(LED_PIN1, LOW);
  digitalWrite(LED_PIN2, LOW);

  Serial.println("IR Smart Home Ready...");
}

void loop() {

  if (IrReceiver.decode()) {

    unsigned long code =
      IrReceiver.decodedIRData.decodedRawData;

    Serial.print("Received: ");
    Serial.println(code, HEX);

    // Lamp
    if (code == ON_CODE) {

      digitalWrite(LED_PIN, HIGH);
      Serial.println("LAMP ON");
    }

    if (code == OFF_CODE) {

      digitalWrite(LED_PIN, LOW);
      Serial.println("LAMP OFF");
    }

    // Fan
    if (code == ON_CODE1) {

      digitalWrite(LED_PIN1, HIGH);
      Serial.println("FAN ON");
    }

    if (code == OFF_CODE1) {

      digitalWrite(LED_PIN1, LOW);
      Serial.println("FAN OFF");
    }

    // Fridge
    if (code == ON_CODE2) {

      digitalWrite(LED_PIN2, HIGH);
      Serial.println("FRIDGE ON");
    }

    if (code == OFF_CODE2) {

      digitalWrite(LED_PIN2, LOW);
      Serial.println("FRIDGE OFF");
    }

    // OFF ALL
    if (code == OFF_ALL) {

      digitalWrite(LED_PIN, LOW);
      digitalWrite(LED_PIN1, LOW);
      digitalWrite(LED_PIN2, LOW);

      Serial.println("ALL OFF");
    }

    IrReceiver.resume();
  }
}