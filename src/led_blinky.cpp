#include "led_blinky.h"

void led_blinky(void *pvParameters){
    pinMode(LED_GPIO, OUTPUT);

    uint8_t pulse_count = 1;

    while(1) {
        if (!is_task_1_running) {
            digitalWrite(LED_GPIO, LOW);
            vTaskDelay(100);
            continue;
        }

        for (uint8_t i = 0; i < pulse_count; i++) {
            digitalWrite(LED_GPIO, HIGH);  // turn the LED ON
            vTaskDelay(100);
            digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
            vTaskDelay(100);
        }

        pulse_count++;
        if (pulse_count > 5) {
            pulse_count = 1; // Reset pulse count after reaching 5
        }

        vTaskDelay(1000); // Wait for 1 second before the next pulse sequence
    }
}