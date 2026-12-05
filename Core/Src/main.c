/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h> //You are permitted to use this library, but currently only printf is implemented. Anything else is up to you!
#include "kernel.h"

/**
  * @brief  The application entry point.
  * @retval int
  */

typedef struct {
	unsigned int a;
	unsigned int b;
} st_args;

st_args data; //global var zeroed

// does not yield
void varUpdate(void* p_args)
{
	while (1)
	{
		data.a += 1;
		data.b += 1;

		if (data.a > 100000000)
		{
			data.a = 0;
			data.b = 0;
		}
	}
}

// yields
void varPrint(void* p_args)
{
	while (1)
	{
		st_args values = *(st_args*)p_args;
		printf("%u %u\r\n", values.a, values.b);
		osYield();
	}
}

void jumpAssembly(void* fcn)
{
	__asm("MOV PC, R0");
}

void print_chill()
{
	__asm("SVC #0");
}

void print_stressed()
{
	__asm("SVC #1");
}

int main(void)
{

  /* MCU Configuration: Don't change this or the whole chip won't work!*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  /* MCU Configuration is now complete. Start writing your code below this line */

  //lab 4
  osKernelInitialize();
  osCreateThreadWithDeadline(varUpdate, NULL, 20); // set timeslice of 20 ms
  osCreateThread(varPrint, &data);
  osKernelStart();
}
/* USER CODE END 3 */

