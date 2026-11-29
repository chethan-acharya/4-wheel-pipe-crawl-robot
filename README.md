# 4-wheel-pipe-crawl-robot
# Pipe Inspection Robot

## Project Overview
The Pipe Inspection Robot is an IoT-based robotic system designed to inspect pipelines and detect harmful gases.

## Components Used
- ESP8266 NodeMCU
- Ultrasonic Sensor (HC-SR04)
- MQ-2 Gas Sensor
- 4WD Robot Chassis
- Motor Driver
- DC Motors

## Technologies Used
- C++ (Arduino IDE)
- HTML
- CSS
- JavaScript

## Features
- Wireless robot control through Wi-Fi
- Forward, backward, left and right movement
- Real-time distance measurement
- Gas leakage detection
- Web-based monitoring dashboard
- Gas level warning system

## Working Principle
The ESP8266 creates a Wi-Fi access point. Users connect to the robot through a mobile phone or computer and access its web dashboard at 192.168.4.1.

The ultrasonic sensor measures distance, while the MQ-2 sensor monitors gas levels. The robot is controlled through buttons on the webpage.

## How to Run
1. Open the `.ino` file in Arduino IDE.
2. Install the ESP8266 board package.
3. Connect the ESP8266 NodeMCU.
4. Select the correct board and COM port.
5. Upload the code.
6. Connect to the Wi-Fi network `Pipe_Inspection`.
7. Open `192.168.4.1` in a browser.
