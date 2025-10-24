/**
 * @file main.c
 */
#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include "stdio.h"
#include "stdint.h"
#include "register_read_bits.h"
#include "espressif/esp_common.h"
#include "esp/uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "esp8266.h"

TaskHandle_t ReadRegisterDemoHandle = NULL;

void ReadRegisterTask(void *pvParameters __attribute__((unused))){
    printf("\n========== REGISTER READ/WRITE DEMO ==========\n");
    
    // Ghi toàn bo 32-bit
    reg_ctrl_write_all(0x0000ABCD);
    reg_ctrl_print();
    vTaskDelay(pdMS_TO_TICKS(100));

    // Set/clear tung bit rieng le
    reg_ctrl_set_bit(0, 1); // Bat bit-0 (Bit 0 la bit dau tien - bit enable)
    reg_ctrl_set_bit(4, 1); // Bat bit-4 (Bit dau tien cua Mode)
    reg_ctrl_set_bit(8, 0); // Tat bit-8 (Bit nam trong Mode)
    reg_ctrl_print();
    vTaskDelay(pdMS_TO_TICKS(100));

    // Ghi theo tung bit-field (struct bits)
    reg_ctrl_bits_t newBits = {
        .enable = 1,
        .mode = 3,
        .value = 0x5A,
        .interrupt = 1,
        .error = 0,
    #if USE_EXTENDED_MODE
        .debug = 0x9,
    #else
        .reversed = 0,
    #endif
        .reversed2 = 0
    };

    reg_ctrl_write_field_ver1(&newBits);
    reg_ctrl_print();
    vTaskDelay(pdMS_TO_TICKS(100));

    // Ghi toan bo union 
    reg_ctrl_t newReg = {
        .all = 0xCAFEBABE
    };
    reg_ctrl_write_reg(&newReg);
    reg_ctrl_print();
    
    // In ra layout cua register (vi tri cac byte)
    reg_ctrl_debug_layout();

    while(1){
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void user_init(void){
    uart_set_baud(0, 115200);
    vTaskDelay(1);
    xTaskCreate(ReadRegisterTask, "ReadRegisterTask", 256, NULL, 1, &ReadRegisterDemoHandle);
}

#ifdef __cplusplus
}
#endif // __cplusplus