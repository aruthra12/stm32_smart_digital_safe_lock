#ifndef LCD_I2C_H
#define LCD_I2C_H
#include "stm32f1xx_hal.h"
#include <stdint.h>
#define LCD_ADDR (0x27U << 1)
void lcd_init(void);
void lcd_send_cmd(uint8_t cmd);
void lcd_send_data(uint8_t data);
void lcd_send_string(const char *str);
void lcd_put_cur(uint8_t row, uint8_t col);
void lcd_clear(void);
#endif
