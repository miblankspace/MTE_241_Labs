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


void print_continuously(void* arg)
{
	  while (1)
	  {
		printf("Hello, PC!\r\n");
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

  uint32_t* MSP_INIT_VAL = *(uint32_t**)0x0;
  printf("MSP Init is: %p\r\n",MSP_INIT_VAL); //note the %p to print a pointer. It will be in hex

  //pt. 1
  //print_continuously(NULL);
  //jumpAssembly((void*)print_continuously);

  //pt. 2
  __asm("SVC #17");
  print_chill();
  print_stressed();

  //lab 3
  osKernelInitialize();
  osCreateThread(print_continuously);
  osKernelStart();
}
/* USER CODE END 3 */

