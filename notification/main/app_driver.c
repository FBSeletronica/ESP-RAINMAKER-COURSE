/* Motion sensor demo: sends notifications to the phone app
   
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

#include <sdkconfig.h>

#include <iot_button.h>
#include <button_gpio.h>
#include <esp_rmaker_core.h>
#include <esp_rmaker_standard_params.h> 
#include <app_reset.h>
#include <esp_log.h> 

#include "app_priv.h"

/* This is the button that is used for Wi-Fi and factory reset */
#define BUTTON_GPIO          CONFIG_EXAMPLE_BOARD_BUTTON_GPIO
#define BUTTON_ACTIVE_LEVEL  0

/* Sensor input GPIO */
#define SENSOR_GPIO          CONFIG_EXAMPLE_SENSOR_GPIO
#define SENSOR_ACTIVE_LEVEL  0
#define SENSOR_HOLD_TIME_MS  5000  // Time the sensor must stay active before the alert

#define WIFI_RESET_BUTTON_TIMEOUT       3
#define FACTORY_RESET_BUTTON_TIMEOUT    10

extern esp_rmaker_device_t *sensor_device;
static bool last_state = false;

static const char *TAG = "app_drive";

static void sensor_push_cb(void *button_handle, void *usr_data)
{
    ESP_LOGI(TAG,"Sensor PUSH Call Back");  
       
    if(last_state == 0)
    {
		last_state = 1;
		esp_rmaker_param_update_and_report(
                esp_rmaker_device_get_param_by_name(sensor_device, "Motion State"),
                esp_rmaker_bool(last_state));
        esp_rmaker_raise_alert("Alguém entrou na sala");
	}
    
}

static void sensor_release_cb(void *button_handle, void *usr_data)
{
    ESP_LOGI(TAG,"Sensor Release Call Back");   
       
    if(last_state == 1)
    {
		last_state = 0;
		esp_rmaker_param_update_and_report(
                esp_rmaker_device_get_param_by_name(sensor_device, "Motion State"),
                esp_rmaker_bool(last_state));
        esp_rmaker_raise_alert("Saiu da sala");
	}
}


void app_driver_init(void)
{
    button_handle_t btn_handle = app_reset_button_create(BUTTON_GPIO, BUTTON_ACTIVE_LEVEL);
    if (btn_handle) {
        /* Register Wi-Fi reset and factory reset functionality on same button */
        app_reset_button_register(btn_handle, WIFI_RESET_BUTTON_TIMEOUT, FACTORY_RESET_BUTTON_TIMEOUT);
    }
    
    /* The sensor is read like a button: active while its output is at SENSOR_ACTIVE_LEVEL */
    button_config_t sensor_cfg = {0};
    button_gpio_config_t sensor_gpio_cfg = {
        .gpio_num = SENSOR_GPIO,
        .active_level = SENSOR_ACTIVE_LEVEL,
    };
    button_handle_t sensor_handle = NULL;
    if (iot_button_new_gpio_device(&sensor_cfg, &sensor_gpio_cfg, &sensor_handle) == ESP_OK) {
        button_event_args_t args = {
            .long_press.press_time = SENSOR_HOLD_TIME_MS,
        };
        /* Called when the sensor stays active for SENSOR_HOLD_TIME_MS */
        iot_button_register_cb(sensor_handle, BUTTON_LONG_PRESS_START, &args, sensor_push_cb, NULL);
        /* Called when the sensor is released after that */
        iot_button_register_cb(sensor_handle, BUTTON_LONG_PRESS_UP, &args, sensor_release_cb, NULL);
    }
}
