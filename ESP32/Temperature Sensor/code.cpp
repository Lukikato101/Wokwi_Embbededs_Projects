#include <DHT.h>
#include <Adafruit_Sensor.h>

#define DHTPIN 25
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");

  dht.begin();
}

void loop() {
  delay(2000);

  // Membaca data dari sensor
  float h = dht.readHumidity();
  float t = dht.readTemperature();        // Celsius
  float f = dht.readTemperature(true);   // Fahrenheit

  // Cek apakah pembacaan gagal
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  // Menghitung Heat Index
  float hif = dht.computeHeatIndex(f, h);
  float hic = dht.computeHeatIndex(t, h, false);

  // Menampilkan data
  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));

  Serial.print(t);
  Serial.print(F(" °C  "));

  Serial.print(f);
  Serial.print(F(" °F  Heat Index: "));

  Serial.print(hic);
  Serial.print(F(" °C  "));

  Serial.print(hif);
  Serial.println(F(" °F"));
}