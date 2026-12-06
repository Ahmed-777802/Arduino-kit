#include <DHT.h>

DHT dht(2, DHT11);

// Sensor and LED pins
const int lightPin = A0;
const int ledPin = 13;
const int lightLimit = 300;

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(ledPin, OUTPUT);
}

// Send sensor readings to Node-RED
void sendReadings(int light, float temperature, float humidity) {
  Serial.print("Light: ");
  Serial.println(light);

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);
}

// Turn on the LED when the room is dark
void controlLED(int light) {
  if (light < lightLimit) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}

void loop() {
  int light = analogRead(lightPin);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  sendReadings(light, temperature, humidity);
  controlLED(light);

  delay(2000);
}
