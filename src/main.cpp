/**
 * @file lab8.cpp
 * @brief  This program demonstrates the use of FreeRTOS tasks to blink two LEDs at different rates on an ESP32 microcontroller. Each LED is controlled by a separate task running on different cores of the ESP32.
 * @details
 *        - The program defines two tasks: `blinkLed1` and `blinkLed2`. Each task is responsible for blinking an LED connected to a specific GPIO pin.
 *        - The `blinkLed1` task blinks an LED connected to GPIO 13 every 500 milliseconds, while the `blinkLed2` task blinks an LED connected to GPIO 26 every 150 milliseconds.
 *        - The tasks are created and pinned to different cores of the ESP32 using `xTaskCreatePinnedToCore`, allowing them to run concurrently without interfering with each other.
 *        - The `loop` function is left empty, as the tasks handle all the LED blinking functionality.
 * @copyright UMPSA ROBOTICS
 * @author LOO HUI KIE
 * @date 09/12/2026
 **/
#include <Arduino.h>

const int LED1_PIN = 13;
const int LED2_PIN = 26;

void blinkLed1(void *pv) {         // task 1
  pinMode(LED1_PIN, OUTPUT);
  for (;;) {                       // never return
    digitalWrite(LED1_PIN, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(LED1_PIN, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void blinkLed2(void *pv) {         // task 2
  pinMode(LED2_PIN, OUTPUT);
  for (;;) {
    digitalWrite(LED2_PIN, HIGH);
    vTaskDelay(pdMS_TO_TICKS(150));
    digitalWrite(LED2_PIN, LOW);
    vTaskDelay(pdMS_TO_TICKS(150));
  }
}

void setup() {
  xTaskCreatePinnedToCore(
    blinkLed1, "LED1", 2048,
    NULL, 1, NULL, 0);    // core 0

  xTaskCreatePinnedToCore(
    blinkLed2, "LED2", 2048,
    NULL, 1, NULL, 1);    // core 1
}

void loop() {
  vTaskDelay(portMAX_DELAY);
  // the tasks do all the work
}
