# IoT Home Monitoring System

## Project Overview
This project was developed for my Senior Capstone at Indiana University Southeast. The system uses an ESP32 and DHT22 sensor to monitor temperature and humidity through a local webpage. An LED automatically turns on when the temperature reaches 80°F.

## Hardware Components
- ESP32 development board
- DHT22 temperature and humidity sensor
- Breadboard
- Red LED
- 220-ohm resistor
- Jumper wires
- USB data cable

## Software and Tools
- Arduino IDE
- C/C++
- WiFi library
- WebServer library
- DHT sensor library

## System Features
- Temperature and humidity monitoring
- Local web dashboard
- Automatic updates every three seconds
- Automatic LED temperature alert
- Local Wi-Fi connectivity

## Setup Instructions
1. Install Arduino IDE and ESP32 board support.
2. Install the required DHT sensor library.
3. Connect the hardware components.
4. Open IoT_Home_Monitoring_System.ino.
5. Enter your own Wi-Fi credentials locally.
6. Compile and upload the program to the ESP32.
7. Open the Serial Monitor at 115200 baud.
8. Enter the displayed IP address into a browser connected to the same Wi-Fi network.

## Author
Colin Kapust

Indiana University Southeast

Senior Capstone - Fall 2026
