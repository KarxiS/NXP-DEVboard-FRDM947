/*
 * Copyright 2016-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    hw3_DU.c
 * @brief   Application entry point.
 */
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
/* TODO: insert other include files here. */

/* TODO: insert other definitions and declarations here. */
volatile int count = 0;
volatile bool button_stiknuty = false;

/* GPIO00_IRQn interrupt handler */
void GPIO0_INT_0_IRQHANDLER(void) {
  /* Get pin flags 0 */
//1.Use GPIO interrupt to detect first edge on the SW3 button - nastavene v IDE,
//neulozilo sa mi to na gite z nejakeho dovodu, ale cez pins som to nastavil
//skusim to este aj cez pc aulu teraz a snad to pojde..

  /* Place your interrupt code here */

  uint32_t pin_flags0 = GPIO_GpioGetInterruptChannelFlags(GPIO0, 0U);
  //tu sa mi vola celkovo z celej gpio0 skupiny, cize pouzijem maskovy trik aby som len sw3 checkoval
  if (pin_flags0 & (1U << BOARD_INITBUTTONSPINS_SW3_GPIO_PIN)) { //0b00100000 vyandujem s maskou , ak nenulove, vrati true
															  //- tu je preto jednotka, lebo flag ma 1 na interruptoch .
															  //pri buttone zas budem kontrolovat naopak - co je nula

	  //2. When GPIO is triggered, start Timer and wait for constant time (20ms)
	  // keep in mind that interrupt can come when timer is already running   
    CTIMER_StartTimer(CTIMER0_PERIPHERAL); 
  }

  /* Clear pin flags 0 */
  GPIO_GpioClearInterruptChannelFlags(GPIO0, pin_flags0, 0U);

  /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F
     Store immediate overlapping exception return operation might vector to incorrect interrupt. */
  #if defined __CORTEX_M && (__CORTEX_M == 4U)
    __DSB();
  #endif
}



void my_callback(uint32_t flags) {
	count++;
	 CTIMER_StopTimer(CTIMER0_PERIPHERAL);
	 //3. When Timer interrupt triggers, check GPIO value
	 uint32_t gpio_read= GPIO_PinRead(BOARD_INITBUTTONSPINS_SW3_GPIO, BOARD_INITBUTTONSPINS_SW3_GPIO_PIN);
	 
   if (gpio_read == 0) {
        button_stiknuty = true; //tu bol povodne printf, ale printf() je pomaly, cize cez flagy do mainu
    }
  }



/*
 * @brief   Application entry point.
 */
int main(void) {

    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif

    PRINTF("947 sa startuje\r\n");

    /* Force the counter to be placed into memory. */
    volatile static int i = 0 ;

    while(1) {
        i++ ;
        if (button_stiknuty) {
            button_stiknuty = false;
            //4. Print anything to console when press signal is accepted
            PRINTF("SW3 stiknute :)\r\n"); //print je draha operacia, treba v maine nie v interrupte,timeri
        }

        __asm volatile ("nop");
    }
    return 0 ;
}
