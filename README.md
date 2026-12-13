# StudyGuard – Smart Productivity Assistant

**Computer Toolkit – Semester Project**

**Student: Ahmed Hassan**

## 1. Project Concept

StudyGuard is a smart desk assistant designed to help students improve their study habits and monitor their study environment.

The system measures temperature, humidity, light and distance using Arduino. It automatically tracks study time when the student is sitting at the desk and pauses when the student leaves.

The joystick allows the student to pause and resume the timer manually. The dashboard displays live sensor readings, statistics and progress towards a 25-minute study goal.

An LED provides a warning when the light level is too low. Users can also adjust the light threshold and control the LED through the dashboard.

The main purpose is to help students manage their study time and create a better study environment.

## 2. Selected Tier: Tier 2

### Tier 1 Requirements

- [x] Clear project concept and target user
- [x] At least two different sensors
- [x] LED reacting to sensor data
- [x] Serial communication
- [x] Data validation using regular expressions
- [x] Real-time dashboard
- [x] Historical chart and gauges
- [x] At least two live statistics
- [x] Threshold warning
- [x] Raw and converted analog values
- [x] Arduino code structured with functions and comments

### Tier 2 Requirements

- [x] At least three input components
- [x] Additional input component: Joystick (not covered in the provided course slides)
- [x] Two-way communication
- [x] Adjustable light threshold
- [x] Rolling average and threshold event counter
- [x] Reset buttons
- [x] Two dashboard pages
- [x] Custom HTML and CSS styling

## 3. Hardware Components

| Component | Arduino Pin | Purpose |
|---|---|---|
| Arduino UNO R3 | USB | Main controller |
| LDR | A0 | Light measurement |
| DHT11 | D2 | Temperature and humidity |
| Joystick | A1 | Pause and resume |
| HC-SR04 | D9 and D10 | Distance measurement |
| LED | D13 | Low-light warning |
| 10kΩ resistor | — | LDR voltage divider |
| 220Ω resistor | — | LED protection |
| Breadboard and wires | — | Circuit connections |

## 4. Live Statistics

| Statistic | Purpose |
|---|---|
| Rolling average temperature | Calculates the average of the last 10 readings to reduce short-term fluctuations. |
| Maximum temperature | Shows the highest recorded temperature during the current monitoring period. |
| Darkness events | Counts how many times the light level enters the low-light range. |
| Total study time | Estimates the time spent at the desk while study tracking is enabled. |
| Study goal progress | Shows progress towards a 25-minute study session. |

### Analog Conversion

The LDR produces a raw analog reading between 0 and 1023.

Relative Light Level (%) = (Raw Value / 1023) × 100

This makes the reading easier to understand. It represents a relative light level, not a calibrated measurement in lux.

## 5. Dashboard

### Room Monitoring

- Temperature and humidity gauges
- Light level and percentage
- Temperature history chart
- Average and maximum temperature
- Low-light warning
- Darkness event counter and reset button
- Adjustable light threshold
- Manual LED control

### Study Session

- Automatic study timer
- Desk distance and presence status
- Joystick position
- Session status
- Reset study timer button
- Custom 25-minute study goal widget using HTML and CSS

## 6. Serial Communication

The Arduino communicates with Node-RED through USB at 9600 baud.

Each reading is sent on a separate line using the format `Sensor: Value`.

Examples:

- Light: 540
- Temperature: 17.80
- Humidity: 55.00
- Joystick: 507
- Distance: 36.55
- StudySeconds: 30
- StudyEnabled: 1

Node-RED uses a regular expression to validate the message format and separate the sensor name from its numeric value.

### Commands from Node-RED

| Command | Function |
|---|---|
| MODE:ON | Turns the LED on manually |
| MODE:AUTO | Returns the LED to automatic mode |
| LIMIT:300 | Changes the light threshold |
| STUDY:RESET | Resets the study timer |

Each command ends with a newline character.

## 7. How to Run the Project

### Arduino

1. Install Arduino IDE.
2. Install the DHT sensor library by Adafruit.
3. Install Adafruit Unified Sensor.
4. Connect the Arduino through USB.
5. Open `arduino/room_comfort/room_comfort.ino`.
6. Select Arduino UNO and the correct COM port.
7. Upload the sketch.
8. Close Arduino IDE before starting Node-RED.

### Node-RED

Install the following additional packages through Manage Palette:

- `node-red-node-serialport` — version 2.0.3
- `@flowfuse/node-red-dashboard` — version 1.38.0

Start Node-RED using the command `node-red`.

1. Open http://localhost:1880
2. Import `node-red/flows.json`.
3. Configure the serial connection to the Arduino COM port.
4. Set the baud rate to 9600.
5. Deploy the flow.
6. Open http://localhost:1880/dashboard

The COM port used during development was COM5.

## 8. Process and Reflection

### My Original Plan

I started by testing individual Arduino components. My initial idea was a room monitoring system that measured light, temperature and humidity.

During development, I wanted to make the project more useful for students. I added an ultrasonic sensor, a joystick and an automatic study timer.

### Problems and Solutions

One of my biggest problems was the study timer. At first, I calculated the time in Node-RED, but sensor messages did not always arrive at regular intervals. This made the timer unreliable.

I solved this problem by calculating the study time directly on the Arduino using millis() and sending the result to Node-RED.

I also experimented with an LCD and an infrared remote, but I could not make them work reliably. I decided to focus on the working components instead.

### What I Learned

I learned how to connect different sensors, use Arduino functions, communicate through a serial port, process data in Node-RED and create an interactive dashboard.

I also learned how important it is to test components separately before combining them.

### Future Improvements

If I had more time, I would improve cable management, add permanent storage for study sessions and make the presence detection more accurate.

The current system detects presence based on distance. It cannot confirm whether a student is actually studying. The timer estimates study time rather than measuring concentration.

### Sources and Tools

- Arduino IDE
- Arduino documentation
- ELEGOO Arduino Starter Kit
- Computer Toolkit course materials
- Node-RED and FlowFuse Dashboard
- GitHub
- ChatGPT: used for explanations, code examples, debugging, implementation guidance and documentation assistance. I tested the implementation on my physical Arduino setup.

## 9. Project Documentation

The `docs` folder is used for the wiring diagram and photos of the physical setup.
