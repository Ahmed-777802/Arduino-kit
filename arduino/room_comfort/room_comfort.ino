#include <DHT.h>

DHT dht(2, DHT11);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(13, OUTPUT);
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

  if (light < 300) {
    digitalWrite(13, HIGH);
  } else {
    digitalWrite(13, LOW);
  }

  delay(2000);
}
