/** 
 * @file register_read_bits.h
 * @brief Muc dich: Mo phong cach doc/ghi 1 thanh ghi phan cung 32-bit bang 2 cach
 * - Toan bo 32 bit
 * - Truy cap tung bit rieng le
*/

#ifndef _REGISTER_READ_BITS_H
#define _REGISTER_READ_BITS_H

#pragma once

#include "stdio.h"
#include "stdint.h"
#include "stdlib.h"
#include "espressif/esp_common.h"
#include "esp8266.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * @brief Cau truc mo phong thanh ghi dieu khien 32-bit
 * @note Kien truc Xtensa cua ESP8266 co Endianness (thu tu byte trong bo nho) la little-endian
 * \note Nghia la byte chua bit thap nhat nam o dia chi nho nhat
 * 
 * @note Mac dinh Thu tu bit (bit-order) trong moi byte luon tuan theo quy tac:
 * - LSB (bit thap nhat) luon nam ben phai
 * - MSB (bit cao nhat) luon nam ben trai
 * 
 * @note Voi bat ky Endianness nao cung tuan theo Bit-Order nhu vay
 * 
 * @example Vd: 32-bit `0x12345678`
 * - Tren he little-endian: bo nho luu [78][56][34][12] (Byte 78 nam thap nhat)
 * - Tren he big-endian: bo nho luu [12][34][56][78] (Byte 78 nam cao nhat)
 * Trong ca 2 truong hop, bit 0 van la bit thap nhat (LSB) va nam o ben phai
 */

#define USE_EXTENDED_MODE 1

typedef struct {
    // Bit-field
    uint32_t enable : 1; // 1 bit bat tat module (Bit thap nhat) [0]
    uint32_t mode : 3; // 3 bit chon che do [3:1]
    uint32_t value : 8; // 8 bit ghi gia tri du lieu [11:4]
    uint32_t interrupt : 1; // 1 bit ngat [12]
    uint32_t error : 1; // 1 bit bao loi [13]
#if USE_EXTENDED_MODE
    uint32_t debug : 4; // 4 bit debug [17:14]
#else
    uint32_t reversed : 4; // 4 bit du tru [17:14]
#endif
    uint32_t reversed2 : 14; // 14 bit cho phan con lai chua dung (Khong dung) [31:18]
} reg_ctrl_bits_t;

typedef union { // Tat cac cac bien nay deu chia se chung 1 vung nho
    uint32_t all;
    reg_ctrl_bits_t bits;
} reg_ctrl_t;

extern volatile reg_ctrl_t REG_CTRL; //Dat lam volatile de compiler khong toi uu hoa doc/ghi

/**
 * @brief Ham de ghi/thay doi toan bo 32-bit du lieu
 * @param val Gia tri can ghi
 */
void reg_ctrl_write_all(uint32_t val);

/**
 * @brief Ham de thay doi tung bit trong thanh ghi
 * @param bit Vi tri bit can ghi (0- 31)
 * @param val Gia tri bit (0 hoac 1)
 */
void reg_ctrl_set_bit(uint8_t bit, uint8_t val);

/**
 * @brief Ham ghi truc tiep cac field trong struct bits 
 * @note Giup mo phong cach dieu khien tung truong logic cua thanh ghi
 * \note Ghi tung bit-field bang cach truyen con tro (tiet kiem bo nho)
 * 
 * @param newBits Con tro tro den struct chua cac bit-field
 */
void reg_ctrl_write_field_ver1(const reg_ctrl_bits_t *newBits);

/**
 * @brief Ham ghi/doc truc tiep cac field trong struct bits 
 * @note Giup mo phong cac dieu khien tung truong logic cua thanh ghi
 * \note Ghi vao tung bit-field cu the trong thanh ghi (ton bo nho hon)
 * \note Ham che vi khong can thiep duoc toan bo bit-fiele (vi phai them bien tham so)
 */
void __attribute__((unused))reg_ctrl_write_field_ver2(uint8_t enable, uint8_t mode, uint8_t value, 
                               uint8_t interrupt, uint8_t error);

/**
 * @brief Ghi toan bo register bang truyen con tro toi union
 * @param reg Con tro tro den union reg_ctrl_t 
 */
void reg_ctrl_write_reg(const reg_ctrl_t *reg);

/**
 * @brief Ham kiem tra thuc te xem bit-field trong `reg_ctrl_bits_t` nam o vi tri nao
 * trong thanh ghi 32-bit tren ESP8266 (mo phong)
 */
void reg_ctrl_debug_layout(void);

/**
 * @brief Ham in ra trang thai cua thanh ghi dieu khien (debug)
 */
void reg_ctrl_print(void);

#endif //_REGISTER_READ_BITS_H

#ifdef __cplusplus
}
#endif // __cplusplus