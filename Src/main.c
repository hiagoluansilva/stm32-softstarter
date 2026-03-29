/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "i2c-lcd.h"
#include "stdio.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define NDMA 1
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t config=0;
uint8_t ativo=0;
uint8_t deb=0;
uint8_t temp_sub=3;
char str_temp_sub[2];
uint8_t temp_des=3;
char str_temp_des[2];
uint8_t config_tela=0;
uint16_t namostras[NDMA];
uint16_t second_namostras[NDMA];
uint16_t ch0;
uint16_t ch1;
uint8_t pulsedown=0;
uint16_t limit=338;
char str_estado[20];
char str_corrente[20];
char str_temp_res[20];
char str_velocidade[20];
uint8_t tempo_res=3;
char estado[10];
char estado_acc[10]={'A','c','e','l','e','r','a','n','d','o'};
char estado_stop[10]={'P','a','r','a','d','o',' ',' ',' ',' '};
char estado_reg[10]={'R','e','g','i','m','e',' ',' ',' ',' '};
char estado_des[10]={'D','e','s','a','c','e','l','e','r','.'};
float corrente;
int velocidade;
static unsigned short int conta=0;
static unsigned short int entra=0;
int emerg=0;
static int novo_arr_sub=0;
static int novo_arr_des=0;
char clear[20];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void configuracao(void);
void emergencia(void);
void tela_principal(void);
void inicia_ppm(void);
void limpa(void);
void debouncer(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */
  

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM3_Init();
  MX_TIM10_Init();
  MX_TIM11_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_TIM8_Init();
  MX_I2C1_Init();
  MX_ADC2_Init();
  MX_TIM13_Init();
  MX_TIM9_Init();
  /* USER CODE BEGIN 2 */

  //HAL_TIM_Base_Start(&htim8);//Timer para trigger out dos ADC's 1 e 2...
  //HAL_ADC_Start_DMA(&hadc1, namostras, NDMA);
  //HAL_ADC_Start_DMA(&hadc2, second_namostras, NDMA);
  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);//Para Bypass...
  lcd_init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  configuracao();
	  emergencia();
	  tela_principal();
	  inicia_ppm();
	  debouncer();
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage 
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void limpa(void)
{
	sprintf(clear,"                    ");
	lcd_send_cmd(0x80|0x00);
	lcd_send_string(clear);
	lcd_send_cmd(0x80|0x40);
	lcd_send_string(clear);
	lcd_send_cmd(0x80|0x14);
	lcd_send_string(clear);
	lcd_send_cmd(0x80|0x54);
	lcd_send_string(clear);
};

void debouncer(void)
{
	if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_0)))
	{
		HAL_TIM_Base_Start_IT(&htim13);
	};

	if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4)))
	{
		HAL_TIM_Base_Start_IT(&htim13);
	};

	if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_5)))
	{
		HAL_TIM_Base_Start_IT(&htim13);
	};

	if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_6)))
	{
		HAL_TIM_Base_Start_IT(&htim13);
	};

	if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13)))
	{
		HAL_TIM_Base_Start_IT(&htim13);
	};
};


void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (pulsedown==0) // se pulso estiver desligado
	{
		//HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_1,limit+10);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);

		pulsedown=1;
	}
	else
	{
		//HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_1,limit);
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);
		pulsedown=0;
	}
	if(emerg)
	{
		htim->Instance->CNT=0;
		pulsedown=0;
	}

}


void inicia_ppm(void)
{
	if(conta==1)
	{
		novo_arr_sub=67*temp_sub;
		novo_arr_des=67*temp_des;
		HAL_TIM_Base_Start_IT(&htim10);//Timer para rampa de subida...
		HAL_TIM_OC_Start_IT(&htim3,TIM_CHANNEL_1);//Timer responsável pelo PPM.
		HAL_TIM_Base_Start_IT(&htim11);//Timer para rampa de descida...
		conta=2;//Sai da condição de conta==1.
		HAL_TIM_Base_Start_IT(&htim9);//Habilita timer para Tempo Restante.
	}
}

void configuracao(void)
{
	while(config)
	{
		if(!(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_3) && GPIO_PIN_3))
		{
			deb=1;
			HAL_Delay(200);
		}

		if(config_tela==1)
		{
			if(!(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1) && GPIO_PIN_1))
			{
				temp_sub--;
				HAL_Delay(200);
			}

			if(!(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_2) && GPIO_PIN_2))
			{
				temp_sub++;
				HAL_Delay(200);
			}

			if(temp_sub<3)
			{
				temp_sub=3;
			}


			if(temp_sub>55)
			{
				temp_sub=55;
			}

			sprintf(str_temp_sub,"%d",temp_sub);

			limpa();
			lcd_send_cmd (0x80|0x41);
			lcd_send_string("Tempo de Subida(s)");
			lcd_send_cmd (0x80|0x1D);
			lcd_send_string(str_temp_sub);
			lcd_send_cmd (0x80|0x54);
			lcd_send_string(" ");

			if(deb)
			{
			   config_tela=2;
			   deb=0;
			}
		}

		else if(config_tela==2)
		{
			if(!(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1) && GPIO_PIN_1))
			{
				temp_des--;
				HAL_Delay(200);
			}

			if(!(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_2) && GPIO_PIN_2))
			{
				temp_des++;
				HAL_Delay(200);
			}

			if(temp_des<3)
			{
				temp_des=3;
			}

			if(temp_des>55)
			{
				temp_des=55;
			}

			sprintf(str_temp_des,"%d",temp_des);

			limpa();
			lcd_send_cmd (0x80|0x41);
			lcd_send_string("Tempo de Descida(s)");
			lcd_send_cmd (0x80|0x1D);
			lcd_send_string(str_temp_des);

			if(deb)
			{
				config_tela=0;
				config=0;
				deb=0;
				entra=1;
				tempo_res=temp_sub;
				//lcd_send_cmd (0x1);
				HAL_Delay(10);
			}
		}
	}
}

void emergencia(void)
{
	while(emerg)
	{
		HAL_TIM_OC_Stop_IT(&htim3,TIM_CHANNEL_1);//Para o Output Compare
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);
		HAL_TIM_Base_Stop_IT(&htim11);
		HAL_TIM_Base_Stop_IT(&htim10);
		limpa();
		config_tela=0;
		config=0;
		deb=0;
		conta=0;
		ativo=0;
		limit=338;
		tempo_res=temp_sub;
		lcd_send_cmd (0x80|0x47);
		lcd_send_string("PARADA");
		lcd_send_cmd (0x80|0x1B);
		lcd_send_string("MANUAL");
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);
		if(!(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_3) && GPIO_PIN_3))
		{
			emerg=0;
			limpa();
		}


	};
}

void tela_principal(void)
{
	if(((limit<338)&&(limit>48))&&(conta<3))
	{
		for(int a=0;a<10;a++)
			estado[a]=estado_acc[a];
	}
	if(((limit<338)&&(limit>48))&&(conta==3))
	{
		for(int a=0;a<10;a++)
			estado[a]=estado_des[a];
	}
	if(limit==48)
	{
		for(int a=0;a<10;a++)
			estado[a]=estado_reg[a];
	}
	if(limit == 338)
	{
		for(int a=0;a<10;a++)
			estado[a]=estado_stop[a];
	}
	limpa();
	sprintf(str_estado,"Estado:   %s", estado);
	sprintf(str_corrente,"Corrente: %.2f mA", corrente);
	sprintf(str_velocidade,"Velocidade: %i RPM",velocidade);
	sprintf(str_temp_res,"Tempo Restante: %i S",tempo_res);
	lcd_send_cmd (0x80|0x00);
	lcd_send_string(str_estado);
	lcd_send_cmd (0x80|0x40);
	lcd_send_string(str_corrente);
	lcd_send_cmd (0x80|0x14);
	lcd_send_string(str_velocidade);
	lcd_send_cmd (0x80|0x54);
	lcd_send_string(str_temp_res);
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM13)
	{
		if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_0)))
		{
			if(!config && !ativo && !config_tela && !emerg)
				{
					config=1;
					config_tela=1;
				};
		};


		if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4)))
		{
			if(!config && ativo && !config_tela)// trocar !ativo para ativo no fim dos testes
				{
					emerg=1;
				}
		};

		if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_5)))
		{
			  if(conta==0)
			  {
				  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);
				  conta=1;
				  ativo=1;
			  }
		};

		if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_6)))
		{
			  if(conta==2)
			  {
				  if(limit<=48)
				  {
					  conta=3;
					  tempo_res=temp_des;
				  }
			  }
		};

		if((!HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13)))
			{
			HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_5);
			};


		HAL_TIM_Base_Stop_IT(&htim13);
	};


	if(htim->Instance == TIM9)
	{
		if(conta==2)
		{
			tempo_res-=1;
			if(tempo_res<0)
				tempo_res=0;
		}
		if(conta==3)
		{
			tempo_res-=1;
			if(tempo_res<0)
				tempo_res=0;
		}
	}

	if(htim->Instance == TIM10)
	{
		if(entra)//Antes de qualquer operação, troca-se o Arr...
		{
			htim->Instance->ARR=novo_arr_sub;//Troca arr
			entra=0;//Troca variavel pra não entrar mais em if(entra)...
		}

		if(limit<=48)
		{
			entra=entra;
			tempo_res=temp_des;
			htim->Instance->CNT=0;
			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);
			HAL_TIM_Base_Stop_IT(&htim10);
			HAL_TIM_Base_Stop_IT(&htim9);
		}

		else limit-=2;//Caso não tenha alcançado regime...DECREMENTA!


	}
	if(htim->Instance == TIM11)//Timer para rampa de desaceleração.
	{
		if(!entra)
		{
			htim->Instance->ARR=novo_arr_des;//Troca no ARR do timer para mudar o tempo de descida.
			entra=1;//Sai da condição
		}
		if(conta == 3)
		{
			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);
			HAL_TIM_Base_Start_IT(&htim9);//Liga timer do tempo restante
			if(limit >= 338)
			{
				HAL_TIM_OC_Stop_IT(&htim3,TIM_CHANNEL_1);
				htim->Instance->CNT=0;
				HAL_TIM_Base_Stop_IT(&htim11);
				HAL_TIM_Base_Stop_IT(&htim9);
				conta=0;
				ativo=0;
				entra=3;
				tempo_res=temp_sub;
			}
			else limit+=2;

		}
	}


}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	if(hadc->Instance == ADC1)
	{
		ch0=namostras[0];
		HAL_ADC_Start_DMA(&hadc1, namostras, NDMA);
	}
	else if(hadc->Instance == ADC2)
	{
		ch1=second_namostras[0];
		//if(ch1>=4000)/*Teste para detectar se PC0 vai a 3.3v quando condição acontece...*/
		HAL_ADC_Start_DMA(&hadc2, second_namostras, NDMA);
	}
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{ 
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
