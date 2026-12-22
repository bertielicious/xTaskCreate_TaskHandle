#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED 21

void task_LED_blink(void *pvParameters)
{
    bool led_state = 0;
    while(1)
    {
        gpio_set_level(LED, led_state);
        led_state = !led_state;// flip the value of led_state to create a blinking LED pattern
        vTaskDelay(pdMS_TO_TICKS(1000));// converts time in ticks to milliseconds
    }
}

void app_main(void)
{
    TaskHandle_t  TaskHandle = NULL;//A task handle is a reference to a task
    //configure LED pin as an output
    gpio_config_t  led_blink =
    {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = 1ULL<<LED
    };
    gpio_config(&led_blink);

    //create freerTOS task
    xTaskCreate(task_LED_blink, 
                "task_LED_blink",
                2048,
                NULL, 
                5,
                &TaskHandle //The handle can subsequently be used with functions that control or inspect that task
            );
    while(1)
        {

        }
}
