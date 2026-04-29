/*
 * SPDX-FileCopyrightText: 2023 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "nvs_flash.h"
#include "esp_err.h"
#include "esp_log.h"
#include "lvgl.h"
#include "LcdGc9a01.h"
#include "log.h"

// #include "ui.h"



#define TAG "main"



void check_heap_free(void *param)
{
    while(1)
    {
        ESP_LOGI(TAG, "Hello world! Free heap: %d bytes", esp_get_free_heap_size());
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}
extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "starting app_main...");

    esp_err_t err = nvs_flash_init();
	if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
	{
		ESP_ERROR_CHECK(nvs_flash_erase());
		err = nvs_flash_init();
		if (err != ESP_OK)
		{
			LOGE("NVS Init error %s", esp_err_to_name(err));
		}
	}
    
    lcd_gc9a01_init();
    // ui_init();

    // input_manager_init();

    // // led_init();
    
   

    while (1) {
        ESP_LOGI(TAG, "Hello world! Free heap: %d bytes", esp_get_free_heap_size());
        // vTaskDelay(pdMS_TO_TICKS(10000));
        vTaskDelay(pdMS_TO_TICKS(10000));
        // The task running lv_timer_handler should have lower priority than that running `lv_tick_inc`
        // lv_timer_handler();
        //12
    }
}
