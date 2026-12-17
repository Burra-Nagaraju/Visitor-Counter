# Visitor Counter with Greetings

An Arduino UNO-based visitor counting system using dual IR sensors, a 16×2 I2C LCD, and an APR33A3 voice module to track entry, exit, and provide audio greetings in real time.

---

## 1. Project Overview

The Visitor Counter with Greetings is an embedded systems project designed to automatically count the number of people entering and exiting a room or enclosed area.

The system uses an Arduino UNO microcontroller as its main controller and two IR sensors to detect the direction of movement. Based on the sequence of sensor activation, the Arduino identifies whether a person is entering or exiting.

A 16×2 LCD displays the entry count, exit count, and current occupancy. An APR33A3 voice recorder and playback module provides audio greetings when someone enters or exits.

The system reduces manual counting and provides real-time visual and audio feedback. It is suitable for classrooms, offices, libraries, and other public spaces.

## 2. Project Objectives

- Design an automated visitor counting system using Arduino UNO.
- Detect human movement using two IR sensors.
- Differentiate entry and exit based on sensor activation sequence.
- Display visitor information on a 16×2 LCD.
- Integrate the APR33A3 voice module for audio greetings.
- Maintain the current occupancy count.
- Develop a cost-effective and energy-efficient monitoring solution.

## 3. Features

- Automatic entry and exit detection.
- Direction detection using two IR sensors.
- Real-time visitor count.
- 16×2 LCD display.
- Audio greetings using APR33A3.
- Separate entry and exit counters.
- Prevention of negative occupancy count.
- Serial Monitor output for debugging.
- Simple and low-cost hardware implementation.

## 4. System Architecture

The Arduino UNO acts as the central controller.

The two IR sensors provide digital input signals to the Arduino. The Arduino processes the sensor activation sequence and updates the visitor count.

The LCD displays the updated information, while the APR33A3 voice module plays the corresponding pre-recorded audio message through a speaker.

## 5. Block Diagram

![Visitor Counter Block Diagram](images/block_diagram.jpg)

The system consists of:

- Two IR sensors as input devices.
- Arduino UNO as the main controller.
- Power supply for the system.
- LCD display for visual output.
- Voice module for audio output.
- Speaker for playing recorded messages.

## 6. Hardware Components

| Component | Purpose |
|---|---|
| Arduino UNO (ATmega328P) | Main controller |
| IR Sensor 1 | Detects entry movement |
| IR Sensor 2 | Detects exit movement |
| 16×2 LCD | Displays visitor information |
| I2C Module | Reduces LCD connection pins |
| APR33A3 Voice Module | Stores and plays recorded messages |
| 8-ohm Speaker | Audio output |
| Connecting Wires | Hardware connections |
| 5V DC Supply | Power supply |

### Arduino UNO

![Arduino UNO](images/arduino_uno_pinout.jpg)

The Arduino UNO is based on the ATmega328P microcontroller. It processes the sensor inputs and controls the LCD and voice module.

### IR Sensors

![IR Sensor](images/ir_sensor.jpg)

Two IR sensors are used to detect the movement of people.

- Sensor 1 detects the first interruption during entry.
- Sensor 2 detects the first interruption during exit.

The sequence of sensor activation determines the direction of movement.

### 16×2 LCD Display

![LCD Display](images/16x2_lcd.jpg)

The LCD displays the entry count, exit count, and current occupancy.

### I2C Module

![I2C Module](images/i2c_module.jpg)

The I2C interface reduces the number of connections required between the Arduino and LCD.

### APR33A3 Voice Module

![APR33A3 Voice Module](images/apr33a3_voice_module.jpg)

The APR33A3 is an 8-channel voice recording and playback module. It stores pre-recorded audio messages and plays them when triggered by the Arduino.

### Components Overview

![Hardware Components](images/components.jpg)

## 7. Pin Connections

The following pin assignments are used in the original Arduino program.

### Arduino UNO Connections

| Arduino Pin | Component | Function |
|---|---|---|
| D2 | IR Sensor 1 | Entrance detection |
| D3 | IR Sensor 2 | Exit detection |
| D4 | APR33A3 | Entry voice trigger |
| D5 | APR33A3 | Exit voice trigger |
| A4 (SDA) | I2C LCD | Serial data |
| A5 (SCL) | I2C LCD | Serial clock |
| 5V | Modules | Power supply |
| GND | Modules | Common ground |

**Note:** The LCD address used in the program is `0x27`. Verify the actual module connections and power requirements before powering the circuit.

## 8. Working Principle

The system identifies the direction of movement based on the order in which the two IR sensors are triggered.

### Entry Detection

1. A person approaches the entrance.
2. IR Sensor 1 is triggered first.
3. IR Sensor 2 is triggered next.
4. The Arduino identifies the movement as an entry.
5. The entry counter is incremented.
6. The LCD display is updated.
7. The APR33A3 plays the entry greeting.

### Exit Detection

1. A person approaches the exit.
2. IR Sensor 2 is triggered first.
3. IR Sensor 1 is triggered next.
4. The Arduino identifies the movement as an exit.
5. The exit counter is incremented if the exit count is less than the entry count.
6. The LCD display is updated.
7. The APR33A3 plays the exit greeting.

### Sensor Timing

The program uses a timeout of 1000 milliseconds to detect the second sensor after the first sensor is triggered.

It also uses delay functions to reduce repeated counting.

## 9. Counting Logic

The system maintains three variables:

- `in_count`: Total number of people entered.
- `out_count`: Total number of people exited.
- `current_count`: Number of people currently inside.

The current occupancy is calculated using:

**Current Count = Entry Count − Exit Count**

Example:

| Entry Count | Exit Count | Current Count |
|---:|---:|---:|
| 5 | 2 | 3 |
| 10 | 4 | 6 |
| 15 | 8 | 7 |

The program prevents the exit count from exceeding the entry count.

## 10. LCD Display Output

The LCD displays information in the following format:

```text
IN: 5 OUT: 2
Current: 3
```

Where:

- IN represents the total entry count.
- OUT represents the total exit count.
- Current represents the current number of people inside.

## 11. Voice Module Operation

The APR33A3 module is used to provide audio feedback.

Two voice channels are used in the project:

- Entry voice message.
- Exit voice message.

The Arduino triggers the corresponding voice playback pin using a LOW signal and returns it to HIGH after a short delay.

An 8-ohm speaker is connected to the voice module's speaker output.

## 12. Software Requirements

- Arduino IDE 1.8.19 or later.
- Arduino UNO board support.
- LiquidCrystal_I2C library.
- Wire library.
- USB cable for programming.

The IR sensors and APR33A3 are controlled using standard Arduino digital input/output functions.

## 13. Source Code

The original project source code is available here:

`src/Visitor_Counter.ino`

The program includes:

- LCD initialization.
- IR sensor configuration.
- Entry detection logic.
- Exit detection logic.
- Visitor count calculation.
- LCD update function.
- Voice playback function.

## 14. Project Prototype

The following image shows the actual working prototype.

![Working Prototype](images/project_prototype.jpg)

The prototype integrates the Arduino UNO, two IR sensors, LCD display, APR33A3 voice module, speaker, and connecting wires.

## 15. Implementation and Results

The project was implemented by integrating the hardware components and developing the Arduino program.

The system was tested under different entry and exit conditions.

### Observed Results

- IR sensors detected movement when people passed through one after another.
- The Arduino identified entry and exit based on sensor activation order.
- Entry and exit counts were updated correctly under normal operating conditions.
- The LCD displayed the current occupancy in real time.
- The APR33A3 successfully played pre-recorded audio messages.
- Timing delays helped reduce unnecessary repeated triggering.

During testing, some inconsistencies occurred when multiple people entered or exited simultaneously or when someone paused between the sensors.

## 16. Advantages

- Reduces manual visitor counting.
- Provides real-time occupancy information.
- Offers visual and audio feedback.
- Uses low-cost electronic components.
- Simple hardware and software implementation.
- Suitable for small and medium-sized spaces.

## 17. Applications

- Educational institutions.
- Classrooms and laboratories.
- Offices and workplaces.
- Libraries.
- Shopping malls.
- Exhibition halls and museums.
- Cinemas and theatres.
- Temples and public spaces.

## 18. Limitations

- Multiple people moving simultaneously can cause inaccurate counting.
- The system depends on the correct sequence of sensor activation.
- Pausing or moving back and forth between sensors can cause miscounts.
- IR sensors have limited detection range.
- Historical visitor data is not stored.
- Remote monitoring is not available.
- The system cannot identify individual visitors.
- The LCD has limited display capacity.
- The system stops functioning during a power failure unless backup power is provided.

## 19. Future Scope

The project can be enhanced through the following improvements:

- IoT integration for remote monitoring.
- Cloud-based visitor data storage.
- Historical visitor count analysis.
- Advanced sensors for improved detection accuracy.
- RFID integration for visitor identification.
- Facial recognition for access control.
- Automated lighting and fan control.
- Multi-language voice messages.
- Graphical or touchscreen display.
- Automated alerts when maximum occupancy is reached.


## 20. Author

**B. Nagaraju**

**Project:** Visitor Counter with Greetings

**Domain:** Embedded Systems

**Technologies:** Arduino UNO, IR Sensors, I2C, LCD Interfacing, APR33A3 Voice Module.
