#ifndef __MAIN_H
#define __MAIN_H
#ifdef __cplusplus
extern "C" {
#endif
#include "stm32f1xx_hal.h"
void Error_Handler(void);
#define KEY1_Pin GPIO_PIN_0
#define KEY1_GPIO_Port GPIOB
#define KEY2_Pin GPIO_PIN_1
#define KEY2_GPIO_Port GPIOB
#define KEY3_Pin GPIO_PIN_5
#define KEY3_GPIO_Port GPIOB
#define KEY4_Pin GPIO_PIN_3
#define KEY4_GPIO_Port GPIOB
#define ENTER_Pin GPIO_PIN_4
#define ENTER_GPIO_Port GPIOB
#define GREEN_LED_Pin GPIO_PIN_2
#define GREEN_LED_GPIO_Port GPIOA
#define RED_LED_Pin GPIO_PIN_4
#define RED_LED_GPIO_Port GPIOA
extern I2C_HandleTypeDef hi2c1;
extern TIM_HandleTypeDef htim3;
#ifdef __cplusplus
}
#endif
#endif
