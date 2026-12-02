#include <DHT.h>

DHT dht(2, DHT11);

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  int light = analogRead(A0);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  Serial.print("Light: ");
  Serial.println(light);

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  delay(2000);
}
