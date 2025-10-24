#include <stdio.h>
#include <esp_log.h>
#include <button_driver.h>
#include <driver/gpio.h>
#include <esp_timer.h>

#ifdef __cplusplus
  #define EXTERN_C extern "C"
#else 
  #define EXTERN_C extern
#endif //__cplusplus

static const char *TAG = "BUTTON-DRIVER";
static button_callback_t s_btn_cb = NULL; //Con tro ham khoi tao ban dau la NULL
static gpio_num_t s_btn_pin;
static esp_timer_handle_t debounce_timer;
static uint32_t s_debounce_ms;

/**
 * @brief Ham phan hoi event ngat gpio tu button (con tro ham)
 * 
 * @note `IRAM_ATTR`: Nap thang code vao IRAM thay vi flash
 * \note - Muc dich la de CPU fetch lenh ngay lap tuc
 * \note - Tranh khi Flash dang xu ly du lieu CPU khong kip thuc thi lenh ngat gay crash hoat reset
 * \note - Ham xu ly ISR cang ngan cang tot
*/
static inline void IRAM_ATTR button_isr_handler(void *arg){
  //Vo hieu hoa ngat de tranh debounce gay anh huong
  gpio_intr_disable(s_btn_pin);

  //Restart timer debounce
  esp_timer_stop(debounce_timer);

  //Bat dau kich hoat timer debounce sau 50ms
  esp_timer_start_once(debounce_timer, s_debounce_ms * 1000);
}

EXTERN_C void button_register_callback(button_callback_t cb_func){
  s_btn_cb = cb_func;
}

/**
 * @brief Ham callback bang timer sau debounce
 * @note `callback` trong `esp_timer_create_args_t` 
 * la bien nhan gia tri con tro ham cua `esp_timer_cb_t` kieu (void *args)
*/
static inline void debounce_timer_callback(void *args){
  int level = gpio_get_level(s_btn_pin);

  if(s_btn_cb){  //Khi con tro ham tra ve gia tri nao do
    if(level == LOW){ //Neu level cua button la LOW (keo xuong GND khi nhan)
      s_btn_cb(BUTTON_EVENT_PRESS, s_btn_pin);  //Goi callback 
    }else{
      s_btn_cb(BUTTON_EVENT_RELEASE, s_btn_pin);
    }
  }

  gpio_intr_enable(s_btn_pin); //Bat lai ngat sau debounce
}

EXTERN_C void button_init(uint32_t debounce_ms, gpio_num_t gpio){
  s_btn_pin = gpio;
  s_debounce_ms = debounce_ms;

  gpio_config_t io_conf = {
    .intr_type = GPIO_INTR_ANYEDGE, //Doc ngat ca 2 suon (len va xuong)
    .mode = GPIO_MODE_INPUT,
    .pin_bit_mask = 1ULL << gpio,
    .pull_up_en = GPIO_PULLUP_ENABLE, //Pull-up (de binh thong se la HIGH) 
    .pull_down_en = GPIO_PULLDOWN_DISABLE
  };
  ESP_ERROR_CHECK(gpio_config(&io_conf));

  //Tao timer debounce 
  const esp_timer_create_args_t debounce_args = {
    .callback = debounce_timer_callback,
    .name = "debounce_timer",
  };
  ESP_ERROR_CHECK(esp_timer_create(&debounce_args, &debounce_timer));

  //Cai ISR
  ESP_ERROR_CHECK(gpio_install_isr_service(0));
  ESP_ERROR_CHECK(gpio_isr_handler_add(gpio, button_isr_handler, NULL)); //Them ham phan hoi ngat

  ESP_LOGI(TAG, "Button initialized on GPIO %d with debounce", gpio);
}

EXTERN_C button_event_t __attribute__((unused)) isButtonPressOrRelease(gpio_num_t button){
  return (gpio_get_level(s_btn_pin) == LOW ? BUTTON_EVENT_PRESS : BUTTON_EVENT_RELEASE);
}