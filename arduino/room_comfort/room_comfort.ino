#include <DHT.h>

DHT dht(2, DHT11);

int lightLimit = 300;
bool manualMode = false;

// Arduino setup
void setup() {
  Serial.begin(9600);
  Serial.setTimeout(100);
  dht.begin();
  pinMode(13, OUTPUT);
}

// Receive commands from Node-RED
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

// Send sensor readings
void sendReadings() {
  Serial.print("Light: ");
  Serial.println(analogRead(A0));

  Serial.print("Temperature: ");
  Serial.println(dht.readTemperature());

  Serial.print("Humidity: ");
  Serial.println(dht.readHumidity());

  Serial.print("Joystick: ");
  Serial.println(analogRead(A1));
}

// Control the LED
void controlLED() {
  int light = analogRead(A0);

  if (manualMode || light < lightLimit) {
    digitalWrite(13, HIGH);
  } else {
    digitalWrite(13, LOW);
  }
}

unsigned long lastReading = 0;

void loop() {
  receiveCommands();
  controlLED();

  if (millis() - lastReading >= 2000) {
    sendReadings();
    lastReading = millis();
  }
}
