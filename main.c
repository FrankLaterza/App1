#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

/** 
 * Frank Laterza
 * Space Systems: An LED represents a status beacon on a satellite, blinking at a 
 * precise interval while telemetry data is sent to the console. You must ensure the
 * beacon blinks reliably while system status messages are logged.
 */ 

#define LED_PIN 23

void blink_task() {
  while(1) {
    gpio_set_level(LED_PIN, 1);
    printf("on\n");
    vTaskDelay(200 / portTICK_PERIOD_MS);
    gpio_set_level(LED_PIN, 0);
    printf("off\n");
    vTaskDelay(200 / portTICK_PERIOD_MS);
  }

}

void print_task() {
  while(1) {
    printf("system alive, time=%lu ms\n", (unsigned long)(xTaskGetTickCount()*portTICK_PERIOD_MS));
    vTaskDelay(10000 / portTICK_PERIOD_MS);
  }
}


void app_main() {
  gpio_reset_pin(LED_PIN);
  gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

  xTaskCreate(blink_task, "BlinkTask", 2048, NULL, 1, NULL);
  xTaskCreate(print_task, "PrintTask", 2048, NULL, 1, NULL);

  while (true) {
    vTaskDelay(200 / portTICK_PERIOD_MS);
  }
}
