#include <DHT.h>

DHT dht(2, DHT11);

const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 13;

int lightLimit = 300;
bool manualMode = false;

unsigned long lastReading = 0;

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(100);
  dht.begin();

  pinMode(ledPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

// Receive dashboard commands
void receiveCommands() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command == "MODE:ON") {
      manualMode = true;
    }
    else if (command == "MODE:AUTO") {
      manualMode = false;
    }
    else if (command.startsWith("LIMIT:")) {
      lightLimit = constrain(
        command.substring(6).toInt(), 0, 1023
      );
    }
  }
}

// Measure distance in centimeters
float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

// Send all sensor readings
void sendReadings() {
  Serial.print("Light: ");
  Serial.println(analogRead(A0));

  Serial.print("Temperature: ");
  Serial.println(dht.readTemperature());

  Serial.print("Humidity: ");
  Serial.println(dht.readHumidity());

  Serial.print("Joystick: ");
  Serial.println(analogRead(A1));

  Serial.print("Distance: ");
  Serial.println(readDistance());
}

// Automatic and manual LED control
void controlLED() {
  int light = analogRead(A0);

  if (manualMode || light < lightLimit) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}

void loop() {
  receiveCommands();
  controlLED();

  if (millis() - lastReading >= 2000) {
    sendReadings();
    lastReading = millis();
  }
}
