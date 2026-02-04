/*
 * utils.h
 */

// datasheet  https://www.pololu.com/file/0J1813/SH1106.pdf

#include <stdint.h>
#include "fsl_debug_console.h"

#ifndef DISPLAY_LIB_UTILS_H_
#define DISPLAY_LIB_UTILS_H_

#define SH1106_I2C_ADDRESS  (0x3C)           // addresses 0111100 and 0111101 -> LSB SA0 look at other side of board (jump pad)

void i2c_scan(void);
void sh1106_init(void);

void sh1106_slow_fill(void);
void sh1106_slow_clear(void);
void sh1106_fast_clear(void);

void sh1106_test_sequence(void);
void sh1106_test_write(void);

#endif /* DISPLAY_LIB_UTILS_H_ */
