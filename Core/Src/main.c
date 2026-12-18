#include "main.h"
#include "lcd_i2c.h"
#include <string.h>
I2C_HandleTypeDef hi2c1;
TIM_HandleTypeDef htim3;
static const char password[]="1234";
static char entered[5];
static uint8_t index_pin=0U, failed_attempts=0U;
#define LOCKED_PULSE 1000U
#define UNLOCKED_PULSE 2000U
#define MAX_ATTEMPTS 3U
static void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM3_Init(void);
void HAL_TIM_MspPostInit(TIM_HandleTypeDef *tim);
static void show_prompt(void);
static void check_key(GPIO_TypeDef *port,uint16_t pin,char digit);
static void submit_pin(void);
int main(void)
{
 HAL_Init(); SystemClock_Config(); MX_GPIO_Init(); MX_I2C1_Init(); MX_TIM3_Init();
 lcd_init(); HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
 __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,LOCKED_PULSE); show_prompt();
 while(1)
 {
  if(failed_attempts>=MAX_ATTEMPTS){lcd_clear();lcd_put_cur(0,0);lcd_send_string("LOCKED OUT");lcd_put_cur(1,0);lcd_send_string("RESET REQUIRED");HAL_GPIO_WritePin(RED_LED_GPIO_Port,RED_LED_Pin,GPIO_PIN_SET);while(1) HAL_Delay(100);}
  check_key(KEY1_GPIO_Port,KEY1_Pin,'1'); check_key(KEY2_GPIO_Port,KEY2_Pin,'2');
  check_key(KEY3_GPIO_Port,KEY3_Pin,'3'); check_key(KEY4_GPIO_Port,KEY4_Pin,'4');
  if(HAL_GPIO_ReadPin(ENTER_GPIO_Port,ENTER_Pin)==GPIO_PIN_RESET){HAL_Delay(25);if(HAL_GPIO_ReadPin(ENTER_GPIO_Port,ENTER_Pin)==GPIO_PIN_RESET){while(HAL_GPIO_ReadPin(ENTER_GPIO_Port,ENTER_Pin)==GPIO_PIN_RESET) HAL_Delay(5);submit_pin();}}
  HAL_Delay(5);
 }
}
static void check_key(GPIO_TypeDef *port,uint16_t pin,char digit)
{
 if(HAL_GPIO_ReadPin(port,pin)==GPIO_PIN_RESET){HAL_Delay(25);if(HAL_GPIO_ReadPin(port,pin)==GPIO_PIN_RESET){while(HAL_GPIO_ReadPin(port,pin)==GPIO_PIN_RESET) HAL_Delay(5);if(index_pin<4U){entered[index_pin++]=digit;entered[index_pin]='\0';lcd_put_cur(1,0);for(uint8_t i=0;i<index_pin;i++)lcd_send_data('*');for(uint8_t i=index_pin;i<4U;i++)lcd_send_data('_');}}}
}
static void submit_pin(void)
{
 if(index_pin!=4U){lcd_put_cur(1,0);lcd_send_string("ENTER 4 DIGITS  ");HAL_Delay(800);show_prompt();return;}
 if(strcmp(entered,password)==0){HAL_GPIO_WritePin(GREEN_LED_GPIO_Port,GREEN_LED_Pin,GPIO_PIN_SET);HAL_GPIO_WritePin(RED_LED_GPIO_Port,RED_LED_Pin,GPIO_PIN_RESET);lcd_clear();lcd_put_cur(0,0);lcd_send_string("ACCESS GRANTED");lcd_put_cur(1,0);lcd_send_string("UNLOCKING...");__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,UNLOCKED_PULSE);HAL_Delay(3000);__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,LOCKED_PULSE);HAL_GPIO_WritePin(GREEN_LED_GPIO_Port,GREEN_LED_Pin,GPIO_PIN_RESET);failed_attempts=0U;}
 else{failed_attempts++;HAL_GPIO_WritePin(RED_LED_GPIO_Port,RED_LED_Pin,GPIO_PIN_SET);HAL_GPIO_WritePin(GREEN_LED_GPIO_Port,GREEN_LED_Pin,GPIO_PIN_RESET);lcd_clear();lcd_put_cur(0,0);lcd_send_string("ACCESS DENIED");lcd_put_cur(1,0);lcd_send_string("TRY AGAIN");HAL_Delay(1200);HAL_GPIO_WritePin(RED_LED_GPIO_Port,RED_LED_Pin,GPIO_PIN_RESET);}
 memset(entered,0,sizeof(entered));index_pin=0U;if(failed_attempts<MAX_ATTEMPTS)show_prompt();
}
static void show_prompt(void){lcd_clear();lcd_put_cur(0,0);lcd_send_string("ENTER PASSWORD");lcd_put_cur(1,0);lcd_send_string("____");}
static void SystemClock_Config(void)
{
 RCC_OscInitTypeDef osc={0};RCC_ClkInitTypeDef clk={0};__HAL_RCC_AFIO_CLK_ENABLE();__HAL_RCC_PWR_CLK_ENABLE();__HAL_AFIO_REMAP_SWJ_NOJTAG();
 osc.OscillatorType=RCC_OSCILLATORTYPE_HSE;osc.HSEState=RCC_HSE_ON;osc.HSEPredivValue=RCC_HSE_PREDIV_DIV1;osc.HSIState=RCC_HSI_ON;osc.PLL.PLLState=RCC_PLL_ON;osc.PLL.PLLSource=RCC_PLLSOURCE_HSE;osc.PLL.PLLMUL=RCC_PLL_MUL9;if(HAL_RCC_OscConfig(&osc)!=HAL_OK)Error_Handler();
 clk.ClockType=RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;clk.SYSCLKSource=RCC_SYSCLKSOURCE_PLLCLK;clk.AHBCLKDivider=RCC_SYSCLK_DIV1;clk.APB1CLKDivider=RCC_HCLK_DIV2;clk.APB2CLKDivider=RCC_HCLK_DIV1;if(HAL_RCC_ClockConfig(&clk,FLASH_LATENCY_2)!=HAL_OK)Error_Handler();
}
static void MX_GPIO_Init(void)
{
 GPIO_InitTypeDef gpio={0};__HAL_RCC_GPIOA_CLK_ENABLE();__HAL_RCC_GPIOB_CLK_ENABLE();__HAL_RCC_AFIO_CLK_ENABLE();HAL_GPIO_WritePin(GPIOA,GREEN_LED_Pin|RED_LED_Pin,GPIO_PIN_RESET);
 gpio.Pin=GREEN_LED_Pin|RED_LED_Pin;gpio.Mode=GPIO_MODE_OUTPUT_PP;gpio.Speed=GPIO_SPEED_FREQ_LOW;HAL_GPIO_Init(GPIOA,&gpio);
 gpio.Pin=KEY1_Pin|KEY2_Pin|KEY3_Pin|KEY4_Pin|ENTER_Pin;gpio.Mode=GPIO_MODE_INPUT;gpio.Pull=GPIO_PULLUP;HAL_GPIO_Init(GPIOB,&gpio);
}
static void MX_I2C1_Init(void)
{
 hi2c1.Instance=I2C1;hi2c1.Init.ClockSpeed=100000;hi2c1.Init.DutyCycle=I2C_DUTYCYCLE_2;hi2c1.Init.OwnAddress1=0;hi2c1.Init.AddressingMode=I2C_ADDRESSINGMODE_7BIT;hi2c1.Init.DualAddressMode=I2C_DUALADDRESS_DISABLE;hi2c1.Init.OwnAddress2=0;hi2c1.Init.GeneralCallMode=I2C_GENERALCALL_DISABLE;hi2c1.Init.NoStretchMode=I2C_NOSTRETCH_DISABLE;if(HAL_I2C_Init(&hi2c1)!=HAL_OK)Error_Handler();
}
static void MX_TIM3_Init(void)
{
 TIM_OC_InitTypeDef oc={0};htim3.Instance=TIM3;htim3.Init.Prescaler=71;htim3.Init.CounterMode=TIM_COUNTERMODE_UP;htim3.Init.Period=19999;htim3.Init.ClockDivision=TIM_CLOCKDIVISION_DIV1;htim3.Init.AutoReloadPreload=TIM_AUTORELOAD_PRELOAD_DISABLE;if(HAL_TIM_PWM_Init(&htim3)!=HAL_OK)Error_Handler();
 oc.OCMode=TIM_OCMODE_PWM1;oc.Pulse=1500;oc.OCPolarity=TIM_OCPOLARITY_HIGH;oc.OCFastMode=TIM_OCFAST_DISABLE;if(HAL_TIM_PWM_ConfigChannel(&htim3,&oc,TIM_CHANNEL_2)!=HAL_OK)Error_Handler();HAL_TIM_MspPostInit(&htim3);
}
void HAL_I2C_MspInit(I2C_HandleTypeDef *i2c)
{
 GPIO_InitTypeDef gpio={0};if(i2c->Instance==I2C1){__HAL_RCC_I2C1_CLK_ENABLE();__HAL_RCC_GPIOB_CLK_ENABLE();gpio.Pin=GPIO_PIN_6|GPIO_PIN_7;gpio.Mode=GPIO_MODE_AF_OD;gpio.Speed=GPIO_SPEED_FREQ_HIGH;HAL_GPIO_Init(GPIOB,&gpio);}
}
void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *tim){if(tim->Instance==TIM3)__HAL_RCC_TIM3_CLK_ENABLE();}
void HAL_TIM_MspPostInit(TIM_HandleTypeDef *tim)
{
 GPIO_InitTypeDef gpio={0};if(tim->Instance==TIM3){__HAL_RCC_GPIOA_CLK_ENABLE();gpio.Pin=GPIO_PIN_7;gpio.Mode=GPIO_MODE_AF_PP;gpio.Speed=GPIO_SPEED_FREQ_HIGH;HAL_GPIO_Init(GPIOA,&gpio);}
}
void Error_Handler(void){__disable_irq();while(1){}}
