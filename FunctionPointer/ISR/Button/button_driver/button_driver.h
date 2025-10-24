#ifndef _BUTTON_DRIVER_H
#define _BUTTON_DRIVER_H

#pragma once 

#ifdef __cplusplus
  #define EXTERN_C extern "C"
#else 
  #define EXTERN_C extern
#endif //__cplusplus

#include <stdio.h>
#include <driver/gpio.h>

#ifndef HIGH 
  #define HIGH  1
#endif // HIGH

#ifndef LOW
  #define LOW   0
#endif // LOW

typedef enum {
  BUTTON_EVENT_PRESS = 0,
  BUTTON_EVENT_RELEASE
} button_event_t;

//Khoi tao prototype con tro ham: truyen event (press/release) va gpio
typedef void (*button_callback_t)(button_event_t event, gpio_num_t gpio);

/**
 * @brief Ham khoi tao button (gpio + timer)
 */
EXTERN_C void button_init(uint32_t debounce_ms, gpio_num_t gpio);

/**
 * @brief Ham dang ky callback ngat tu event button
 * 
 * @note Ham nay cho phep dang ky mot callback se duoc goi khi 
 * co su kien nhan hoac tha nut
 * 
 * @param cb_func Con tro ham callback do nguoi dung cung cap.
 * Ham nay phai co prototype `void my_cb(button_event_t event, gpio_num_t pin)`.
 */
EXTERN_C void button_register_callback(button_callback_t cb_func);

/**
 * @brief Ham de xac dinh xem nut ban dang duoc nhan hay tha
 */
EXTERN_C button_event_t __attribute__((unused))isButtonPressOrRelease(gpio_num_t button);

#endif //_BUTTON_DRIVER_H
