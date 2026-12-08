/**
 * @file lab5b.cpp
 * @brief Serial Communication Example:
 *        This program demonstrates how to use serial communication to send commands from a computer to an ESP32 microcontroller. The program listens for specific commands ("on" or "off") sent via the Serial Monitor and forwards them to a secondary serial port (Serial2) connected to another device.
 * @details
 *        - The program initializes two serial ports: Serial for communication with the computer and Serial2 for communication with a secondary device.
 *        - It continuously checks for user input from the Serial Monitor. When a command is received
 * @copyright UMPSA ROBOTICS
 * @author LOO HUI KIE
 * @date 29/12/2024
 **/
#include <Arduino.h>

#define RXD2 16
#define TXD2 17
const int LED_PIN = 26;                          // LED + 100 ohm resistor

void setup() {
  Serial.begin(115200);                          // optional, for debugging
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);   // wire from master
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  if (Serial2.available()) {
    String cmd = Serial2.readStringUntil('\n');
    cmd.trim();

    if (cmd == "on") {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED ON");
    } else if (cmd == "off") {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED OFF");
    }
  }
}