/**
 * @file lab5a.cpp
 * @brief Serial Communication Example:
 *        This program demonstrates how to use serial communication to send commands from a computer to an ESP32 microcontroller. The program listens for specific commands ("on" or "off") sent via the Serial Monitor and forwards them to a secondary serial port (Serial2) connected to another device.
 * @details
 *        - The program initializes two serial ports: Serial for communication with the computer and Serial2 for communication with a secondary device.
 *        - It continuously checks for user input from the Serial Monitor. When a command is received ("on" or "off"), it sends the command to Serial2 and provides feedback in the Serial Monitor.
 *        - If an unknown command is received, it prompts the user to use the correct commands
 * @copyright UMPSA ROBOTICS
 * @author LOO HUI KIE
 * @date 29/12/2024
 **/
#include <Arduino.h>

#define RXD2 16
#define TXD2 17

void setup() {
  Serial.begin(115200);                          // USB to laptop
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);   // wire to slave
  Serial.println("Type 'on' or 'off' and press Enter");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();                                  // remove \r and spaces

    if (cmd == "on" || cmd == "off") {
      Serial2.println(cmd);                      // send to slave
      Serial.println("Sent: " + cmd);
    } else {
      Serial.println("Unknown command. Use 'on' or 'off'");
    }
  }
}