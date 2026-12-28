# Smoke/Gas and Flame Detection System


Project Overview:

*The Smoke/Gas and Flame Detection System is an Arduino Uno-based safety monitoring project designed to detect smoke, gas, and flame using sensors. When smoke/gas or flame is detected, the system activates a buzzer alarm and displays an alert message on a 16x2 I2C LCD.

 Components Used:
- Arduino Uno
- MQ Smoke/Gas Sensor
- Flame Sensor
- RG1602A 16x2 I2C LCD
- Buzzer Module
- Jumper Wires
- Breadboard

Pin Connections:

| Component | Pin | Arduino Pin |
|---|---|---|
| MQ Sensor | VCC | 5V |
| MQ Sensor | GND | GND |
| MQ Sensor | A0 | A0 |
| MQ Sensor | D0 | D2 |
| Flame Sensor | VCC | 5V |
| Flame Sensor | GND | GND |
| Flame Sensor | DO | D3 |
| I2C LCD | SDA | A4 |
| I2C LCD | SCL | A5 |
| I2C LCD | VCC | 5V |
| I2C LCD | GND | GND |
| Buzzer | Signal/+ | D4 |
| Buzzer | GND/- | GND |

Working Principle:
1. The MQ sensor monitors smoke and gas levels.
2. The flame sensor detects the presence of flame.
3. Arduino Uno reads the sensor values and checks for detection.
4. When smoke/gas or flame is detected, the buzzer activates.
5. The LCD displays the corresponding alert message.
6. The alarm remains active for 10 seconds after the sensors stop detecting the hazard.
7. When the recovery period ends, the LCD displays "All Clear".

 Key Features:
- Smoke and gas detection
- Flame detection
- Real-time sensor monitoring
- LCD alert messages
- Scrolling alert messages
- Buzzer-based warning system
- 10-second alarm recovery period
- Serial Monitor sensor readings

Software and Libraries:
- Arduino IDE
- Embedded C/C++ for Arduino
- Wire.h
- LiquidCrystal_I2C.h

Arduino Code:
The complete Arduino source code is available in:

`Arduino_Code/smoke_flame_detection.ino`

Project Images:

*Complete Working Project:
![Working Project](Project_Image/working_project.jpeg)

*Hardware Components Explanation:
![Hardware Components](Project_Image/hardware_components.jpeg)

*Hardware Setup:
![Hardware Setup](Project_Image/hardware_setup.jpeg)

How to Run:
1. Open the `.ino` file using Arduino IDE.
2. Install the `LiquidCrystal_I2C` library if it is not already installed.
3. Connect the Arduino Uno to the computer.
4. Select Arduino Uno as the board.
5. Select the correct COM port.
6. Upload the code.
7. Open Serial Monitor at 9600 baud to observe sensor readings.

Conclusion:
This project demonstrates a simple Arduino-based safety monitoring system using smoke/gas and flame sensors. It provides visual and audible alerts to help identify potential fire-related hazards.


Project Category: Embedded Systems and IoT  
Controller: Arduino Uno