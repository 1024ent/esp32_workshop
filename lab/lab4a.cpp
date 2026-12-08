/**
 * @file lab4c.cpp
 * @brief Digital and Analog Input Example: 
 *        This program demonstrates how to read both digital and analog inputs and display the states 
 *        on the Serial Monitor. It reads an analog input from an LDR (Light Dependent Resistor) sensor and a digital input from a slide switch. The program logs the light intensity value and the switch state to the Serial Monitor.
 * 
 * @details
 *        - The program continuously reads the state of the switch and the analog value from the LDR, logging both to the Serial Monitor.
 *        - Serial communication is used to log the switch state and LDR value.
 * @copyright UMPSA ROBOTICS
 * @author LOO HUI KIE
 * @date 29/12/2024
 **/
#include <Arduino.h>

// Define constants for delays
#define short_delay pdMS_TO_TICKS(1000)
#define mid_delay pdMS_TO_TICKS(5000)
#define long_delay pdMS_TO_TICKS(10000)

// Define pin numbers for LEDs, switch, and LDR
constexpr int led1_pin = 13;  // LED 1 pin
constexpr int led2_pin = 26;  // LED 2 pin
constexpr int LDR1_PIN = 34;  // Pin for LDR input
constexpr int switch_pin = 27; // Switch input pin

// Define variables
int switch_state = 0;  // Variable to store the state of the switch

void setup() {
    // Set pin modes for LEDs, switch, and LDR
    pinMode(led1_pin, OUTPUT);   // Set LED 1 as output
    pinMode(led2_pin, OUTPUT);   // Set LED 2 as output
    pinMode(LDR1_PIN, INPUT);   // Set LDR pin as input
    pinMode(switch_pin, INPUT);  // Set switch pin as input
    pinMode(14, OUTPUT);  // Set supply pin

    digitalWrite(14, HIGH);  // Set supply pin to HIGH
    analogReadResolution(12); // Set ADC resolution to 12 bits (0-4095)
    // Start serial communication
    Serial.begin(115200);
}

void loop() {
  int raw = analogRead(LDR1_PIN);
  int mV  = analogReadMilliVolts(LDR1_PIN);
  bool on = digitalRead(switch_pin) == HIGH;
  Serial.printf("LDR %4d (%4d mV) | Switch %s\n",
                raw, mV, on ? "ON" : "OFF");
  delay(200);
}
