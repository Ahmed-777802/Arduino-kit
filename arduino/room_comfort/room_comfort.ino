#include <DHT.h>

DHT dht(2, DHT11);

const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 13;

int lightLimit = 300;
bool manualMode = false;
bool studyEnabled = true;

unsigned long lastReading = 0;
unsigned long studyTime = 0;
unsigned long lastStudyCheck = 0;

bool wasPresent = false;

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
    else if (command == "STUDY:RESET") {
      studyTime = 0;
      wasPresent = false;
      lastStudyCheck = millis();
    }
  }
}

// Control the study session
void controlJoystick() {
  int joystick = analogRead(A1);

  if (joystick < 300 && studyEnabled) {
    studyEnabled = false;
    wasPresent = false;
  }
  else if (joystick > 700 && !studyEnabled) {
    studyEnabled = true;
    wasPresent = false;
  }
}

// Measure distance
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

// Calculate study time
void updateStudyTime(float distance) {
  unsigned long now = millis();

  bool present = distance >= 5 &&
                 distance <= 60 &&
                 studyEnabled;

  if (present && wasPresent) {
    studyTime += now - lastStudyCheck;
  }

  lastStudyCheck = now;
  wasPresent = present;
}

// Send sensor readings
void sendReadings() {
  float distance = readDistance();

  updateStudyTime(distance);

  Serial.print("Light: ");
  Serial.println(analogRead(A0));

  Serial.print("Temperature: ");
  Serial.println(dht.readTemperature());

  Serial.print("Humidity: ");
  Serial.println(dht.readHumidity());

  Serial.print("Joystick: ");
  Serial.println(analogRead(A1));

  Serial.print("Distance: ");
  Serial.println(distance);

  Serial.print("StudySeconds: ");
  Serial.println(studyTime / 1000);

  Serial.print("StudyEnabled: ");
  Serial.println(studyEnabled);
}

// Control the LED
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
  controlJoystick();

  if (millis() - lastReading >= 2000) {
    sendReadings();
    lastReading = millis();
  }
}
