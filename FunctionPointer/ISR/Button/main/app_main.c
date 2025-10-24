#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <button_driver.h>

#define DEBOUNCE_MS   50
#define BUTTON_GPIO   GPIO_NUM_12

static const char *TAG = "_main";

static void my_button_handler(button_event_t event, gpio_num_t gpio){
  if(event == BUTTON_EVENT_PRESS){
    ESP_LOGI(TAG, "Button at gpio %d pressed !", gpio);
  }else{
    ESP_LOGI(TAG, "Button at gpio %d released !", gpio);

  }
}

void app_main(void){
  button_init(DEBOUNCE_MS, BUTTON_GPIO);
  button_register_callback(my_button_handler); //Dang ky ham callback
}