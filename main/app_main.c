#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "esp_log.h"
#include "esp_random.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "MAIN";

static void sensor_data_task(void *pvParameters)
{
    while (1)
    {
        // Generate random sensor data between 0-100
        uint32_t sensor_data = esp_random() % 101;
        
        // Log sensor data for C++ app to read
        printf("SENSOR_DATA: %lu\n", (unsigned long)sensor_data);
        
        // Wait 1 second
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Starting sensor data application");

    // Create task to generate and log sensor data
    xTaskCreate(sensor_data_task, "sensor_data_task", 2048, NULL, 5, NULL);
}