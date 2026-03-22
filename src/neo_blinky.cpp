#include "neo_blinky.h"

void neo_blinky(void *pvParameters){

    Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    strip.begin();
    // Set all pixels to off to start
    strip.clear();
    strip.show();

    uint16_t hue = 0;

    while(1) {
        if (!is_task_2_running) {
            strip.clear();
            strip.show();
            vTaskDelay(100);
            continue; // Skip the rest of the loop if the task is not running
        }

        if (hue >= 65536) {
            hue = 0; // Reset hue to prevent overflow
        }

        for (int i = 0; i < 150; i++) {
            uint32_t color = strip.gamma32(strip.ColorHSV(hue, 255, i));
            strip.fill(color); // Fill the strip with the current color
            strip.show(); // Update the strip
            vTaskDelay(100); // Delay for 100 milliseconds
        }

        for (int i = 150; i > 0; i--) {
            uint32_t color = strip.gamma32(strip.ColorHSV(hue, 255, i));
            strip.fill(color); // Fill the strip with the current color
            strip.show(); // Update the strip
            vTaskDelay(100); // Delay for 100 milliseconds
        }

        hue += 5000; // Increment hue to change color

        // Wait for another 500 milliseconds
        vTaskDelay(500);
    }
}