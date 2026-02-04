/*
 * Copyright 2016-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    MCXN947_Project.c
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

typedef struct {
	uint32_t red;
	uint32_t green;
	uint32_t blue;
} led_states_t;

typedef enum {
    LED_RED,
    LED_GREEN,
	LED_BLUE,
	LED_NONE
} led_color_state;


void delay(int ms) {

	volatile uint32_t delay_count = ms * 25000;
	while (delay_count--) {
		__asm volatile ("nop");

	}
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
    
    uint32_t i= 0;
    led_color_state colorLed = LED_RED;
    led_states_t led_status={1, 1, 1};
    uint32_t sw2_state =1;
    uint32_t sw3_state = 1;

    while(1) {
        i++;

        uint32_t sw2_stateLocal = GPIO_PinRead(BOARD_SW2_GPIO, BOARD_SW2_GPIO_PIN);
        uint32_t sw3_stateLocal = GPIO_PinRead(BOARD_SW3_GPIO, BOARD_SW3_GPIO_PIN);

        if (sw3_stateLocal == 0 &&  sw3_state ==1) {
            delay(10);
            if (GPIO_PinRead(BOARD_SW3_GPIO, BOARD_SW3_GPIO_PIN) == sw3_stateLocal) {
                if(colorLed == LED_RED) {
                    PRINTF("debug test 1 red\r\n");
                    led_status.red = !led_status.red;
                } else if (colorLed == LED_GREEN) {
                    led_status.green = !led_status.green;
                } else if (colorLed == LED_BLUE) {
                    PRINTF("debug test blue1\r\n");
                    led_status.blue = !led_status.blue;
                }
                sw3_state =sw3_stateLocal;
            }
            PRINTF("debug skip\r\n");
            continue;
            
        } else {
            //nic nerob
        }

        if (sw2_stateLocal == 0 && sw2_state == 1) {
            delay(10);
            if (GPIO_PinRead(BOARD_SW2_GPIO, BOARD_SW2_GPIO_PIN) ==sw2_stateLocal) {
                colorLed= (colorLed+1)%3;

                PRINTF("debug test 2-changed colorled\r\n");

                sw2_state = sw2_stateLocal;
            }
            PRINTF("debug skip\r\n");
            continue;
            
        } else {
            //nic nerob
        }
            

        sw3_state = sw3_stateLocal;
        sw2_state = sw2_stateLocal;

        GPIO_PinWrite(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PIN, led_status.red);
        GPIO_PinWrite(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PIN, led_status.green);
        GPIO_PinWrite(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PIN, led_status.blue);

        __asm volatile ("nop");
    }
    return 0 ;
}
