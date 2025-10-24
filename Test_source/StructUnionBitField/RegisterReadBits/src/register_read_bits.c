#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"
#include "register_read_bits.h"

volatile reg_ctrl_t REG_CTRL;

void reg_ctrl_write_all(uint32_t val){
    REG_CTRL.all = val;
}

void reg_ctrl_set_bit(uint8_t bit, uint8_t val){
    if(bit < 32){
        if(val){
            REG_CTRL.all |= (1U << bit); // Dich den bit can thay doi
        }else{
            REG_CTRL.all &= ~(1U << bit); // Clear bit can thay doi
        }
        
        printf("[SET BIT] Bit %d: %d, New all: 0x%08X\n", bit, val, REG_CTRL.all);
    }else{
        printf("Invalid bit index !\r\n");
        return;
    }
}

void reg_ctrl_write_field_ver1(const reg_ctrl_bits_t *newBits){
    if(!newBits) return;
    REG_CTRL.bits = *newBits;
    printf("[WRITE BITS FIELD VER1] -> all=0x%08X\r\n", REG_CTRL.all);
}

void __attribute__((unused))reg_ctrl_write_field_ver2(uint8_t enable, uint8_t mode, uint8_t value, 
                               uint8_t interrupt, uint8_t error){
    REG_CTRL.bits.enable = enable ? 1 : 0;
    REG_CTRL.bits.mode = mode & 0x07; // Bitmask 3-bit
    REG_CTRL.bits.value = value;  // 8 bit
    REG_CTRL.bits.interrupt = interrupt ? 1 : 0;
    REG_CTRL.bits.error = error ? 1 : 0;

#if USE_EXTENDED_MODE
    REG_CTRL.bits.debug = 0xA;
#endif

    printf("[WRITE BITS FIELD VER2] enable=%d, mode=%u, value=0x%02X, interrupt=%d, error=%d -> all=0x%08X\r\n", 
                                    enable, mode, value, interrupt, error, REG_CTRL.all);

}

void reg_ctrl_write_reg(const reg_ctrl_t *reg){
    if(!reg) return;
    REG_CTRL = *reg;
    printf("[WRITE REG] -> all=0x%08X\r\n", REG_CTRL.all);
}

void reg_ctrl_debug_layout(void){
    reg_ctrl_t reg;
    
    // Moi lan set 1 bit-field = 1 roi in ra gia tri all va lai clear all
    printf("\n===== REG_CTRL BIT LAYOUT TEST =====\n");

    reg.all = 0;
    reg.bits.enable = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "enable", reg.all);

    reg.all = 0;
    reg.bits.mode = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "mode", reg.all);

    reg.all = 0;
    reg.bits.value = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "value", reg.all);

    reg.all = 0;
    reg.bits.interrupt = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "interrupt", reg.all);

    reg.all = 0;
    reg.bits.error = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "error", reg.all);

#if USE_EXTENDED_MODE
    reg.all = 0;
    reg.bits.debug = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "debug", reg.all);
#else
    reg.all = 0;
    reg.bits.reversed = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "reversed", reg.all);
#endif
    reg.all = 0;
    reg.bits.reversed2 = 1;
    printf("Field %-10s -> all = 0x%08X\r\n", "reversed2", reg.all);

    printf("=====================================\n\n");
}

void reg_ctrl_print(void){
    printf("========= REGISTER STATUS =========\r\n");
    printf("All (hex): 0x%08X\r\n", REG_CTRL.all);
    printf("Enable: %u\r\n", REG_CTRL.bits.enable);
    printf("Mode: %u\r\n", REG_CTRL.bits.mode);
    printf("Value: 0x%02X\r\n", REG_CTRL.bits.value);
    printf("Interrupt: %u\r\n", REG_CTRL.bits.interrupt);
    printf("Error: %u\r\n", REG_CTRL.bits.error);
#if USE_EXTENDED_MODE
    printf("Debug: 0x%X\r\n", REG_CTRL.bits.debug);
#else
    printf("Reversed: 0x%X\r\n", REG_CTRL.bits.reversed);
#endif
    printf("===================================\r\n");
}


#ifdef __cplusplus
}
#endif // __cplusplus