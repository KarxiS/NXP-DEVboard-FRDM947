/*
 * Copyright 2016-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    cv5.c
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

/*
 * @brief   Application entry point.
 */
 uint32_t volatile flag = false;
 uint32_t volatile flagReadyX = false;
 uint32_t volatile flagReadyY = false;
 lpadc_conv_result_t  result;
 uint32_t volatile tempAxisX=0;
 uint32_t volatile tempAxisY=0;
 bool volatile conversion_done= false;
 static uint32_t PERIOD = 32744;

/* ADC0_IRQn interrupt handler */
void ADC0_IRQHANDLER(void) {
  uint32_t trigger_status_flag;
  uint32_t status_flag;
  /* Trigger interrupt flags */
  trigger_status_flag = LPADC_GetTriggerStatusFlags(ADC0_PERIPHERAL);
  /* Interrupt flags */
  status_flag = LPADC_GetStatusFlags(ADC0_PERIPHERAL);
  /* Clears trigger interrupt flags */
  LPADC_ClearTriggerStatusFlags(ADC0_PERIPHERAL, trigger_status_flag);
  /* Clears interrupt flags */
  LPADC_ClearStatusFlags(ADC0_PERIPHERAL, status_flag);
  uint32_t count = 0;
  /* Place your code here */

      while(LPADC_GetConvResult(ADC0_PERIPHERAL, &result, 0U)) {

          if(result.commandIdSource == 1) {
              tempAxisX = result.convValue;
              flagReadyX=true;

          }
          else if(result.commandIdSource == 2) {
              tempAxisY = result.convValue;
              flagReadyY=true;
          }



  }

      if(flagReadyX &&flagReadyY ){
	  conversion_done=true;
      }


  /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F
     Store immediate overlapping exception return operation might vector to incorrect interrupt. */
  #if defined __CORTEX_M && (__CORTEX_M == 4U)
    __DSB();
  #endif
}


int main(void) {

    /* Init board hardware. */

	BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif

    PRINTF("Hello World\r\n");
    GPIO_PinWrite(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PIN, 1);
    GPIO_PinWrite(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PIN, 1);
    GPIO_PinWrite(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PIN, 1);
    CTIMER_StartTimer(CTIMER0_PERIPHERAL);
	CTIMER_StartTimer(CTIMER1_PERIPHERAL);


    /* Force the counter to be placed into memory. */
    volatile static int i = 0 ;
    /* Enter an infinite loop, just incrementing a counter. */
    while(1) {
        i++ ;
        conversion_done = false;
        flagReadyX=false;
        flagReadyY=false;
        /* 'Dummy' NOP to allow source level single stepping of
            tight while() loop */
        LPADC_DoSoftwareTrigger(ADC0_PERIPHERAL,1U);
        LPADC_DoSoftwareTrigger(ADC0_PERIPHERAL,2U);

        while(false==conversion_done) {

        }
        PRINTF("current val %d and %d \r\n",tempAxisX , tempAxisY);

        //////////////RED /////////A0 INPUT
            	CTIMER_SetupPwmPeriod(
            	        CTIMER0,
            	        kCTIMER_Match_1,
            	        kCTIMER_Match_0,
            	        PERIOD,
            	        tempAxisY, //ziadny posun
            	        false
            	    );
            	////////GREEN /////////A1 INPUT
            	uint32_t greenIndex = (i+30)%90; //posun o 120 na sinusovke, alebo o tretinu hodnot
            	CTIMER_SetupPwmPeriod(
            	    	        CTIMER0,
            	    	        kCTIMER_Match_1,
            	    	        kCTIMER_Match_3,
								PERIOD,
								tempAxisX,
            	    	        false
            	    	    );




        __asm volatile ("nop");
    }
    return 0 ;
}
