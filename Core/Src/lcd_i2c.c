#include "lcd_i2c.h"
extern I2C_HandleTypeDef hi2c1;
#define LCD_BL 0x08U
#define LCD_EN 0x04U
#define LCD_RS 0x01U
static void write_nibble(uint8_t value, uint8_t rs)
{
 uint8_t data=(uint8_t)((value&0xF0U)|LCD_BL|(rs?LCD_RS:0U));
 uint8_t pulse=(uint8_t)(data|LCD_EN);
 HAL_I2C_Master_Transmit(&hi2c1,LCD_ADDR,&pulse,1,100);
 pulse=(uint8_t)(data&~LCD_EN);
 HAL_I2C_Master_Transmit(&hi2c1,LCD_ADDR,&pulse,1,100);
}
static void lcd_send(uint8_t value,uint8_t rs)
{
 write_nibble(value&0xF0U,rs);
 write_nibble((uint8_t)(value<<4),rs);
}
void lcd_send_cmd(uint8_t cmd)
{
 lcd_send(cmd,0U);
 if(cmd==0x01U||cmd==0x02U) HAL_Delay(2);
}
void lcd_send_data(uint8_t data){lcd_send(data,1U);}
void lcd_send_string(const char *str){if(str) while(*str) lcd_send_data((uint8_t)*str++);}
void lcd_put_cur(uint8_t row,uint8_t col)
{
 const uint8_t offsets[2]={0x00U,0x40U};
 if(row>1U) row=1U; if(col>15U) col=15U;
 lcd_send_cmd((uint8_t)(0x80U|offsets[row]+col));
}
void lcd_clear(void){lcd_send_cmd(0x01U);}
void lcd_init(void)
{
 HAL_Delay(50);
 write_nibble(0x30U,0U); HAL_Delay(5);
 write_nibble(0x30U,0U); HAL_Delay(1);
 write_nibble(0x30U,0U); HAL_Delay(1);
 write_nibble(0x20U,0U); HAL_Delay(1);
 lcd_send_cmd(0x28U); lcd_send_cmd(0x0CU); lcd_send_cmd(0x06U); lcd_clear();
}
