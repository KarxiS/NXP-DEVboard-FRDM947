/*
 * Copyright 2016-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    cv11.c
 * @brief   Application entry point.
 */
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_gpio.h" /* Pridane pre istotu, ak by chybalo v board.h */

/* --- TYPEDEFS & CONSTANTS --- */

typedef enum {
    LCD_COMMAND,
    LCD_CHAR
} MessageType_t;

const uint8_t LCD_DATA_DELAY_MS = 1U;
const uint8_t LCD_HOME_CMD_DELAY_MS = 2;
const uint8_t LCD_START_UP_DELAY_MS = 15;
const uint8_t LCD_INIT_DELAY_MS = 5;
const uint8_t LCD_MODE_4BITS = 0x2C;
const uint8_t LCD_CONTROL = 0x8;
const uint8_t LCD_CONTROL_DISPLAY_ON = 0x4;
const uint8_t LCD_CONTROL_CURSOR = 0x2;
const uint8_t LCD_CONTROL_CURSOR_BLINKING = 0x1;
const uint8_t LCD_COMMAND_CLEAR = 0x1;
const uint8_t LCD_COMMAND_HOME = 0x2;

/* --- FUNCTION PROTOTYPES --- */
/* (Tieto musia byt pred main funkciu) */
void LCD_Send(uint8_t data, MessageType_t type);
void LCD_Init(void);
void LCD_Delay(uint32_t ms);
void LCD_Clear(void);
void LCD_Print(char* string);
void LCD_SetPosition(uint8_t x, uint8_t y);

/* --- MAIN FUNCTION --- */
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

    PRINTF("Initializing LCD...\r\n");

    /* Initialize the LCD Module */
    LCD_Init();

    /* Print a string to the display */
    LCD_Print("Hello World!");
    
    /* Set cursor to the beginning of the second line */
    LCD_SetPosition(0, 1);
    LCD_Print("Homework done!");

    /* Force the counter to be placed into memory. */
    volatile static int i = 0 ;

    /* Enter an infinite loop, just incrementing a counter. */
    while(1) {
        i++ ;
        /* 'Dummy' NOP to allow source level single stepping of
            tight while() loop */
        __asm volatile ("nop");
    }
    return 0 ;
}

/* --- LCD IMPLEMENTATION --- */

void LCD_Send(uint8_t data, MessageType_t type) {
    // TODO: Set RS pin to a correct value.
    // Učiteľov kód: priamo používa premennú 'type' (0 alebo 1)
    GPIO_PinWrite(LCD_RS_GPIO, LCD_RS_GPIO_PIN, type);

    // TODO: Set RW pin to a correct value.
    GPIO_PinWrite(LCD_RW_GPIO, LCD_RW_GPIO_PIN, 0);

    // TODO: Set D7-D4 pins to the higher order bits of the transfered data.
    uint8_t upper = data >> 4;

    // Vymaž staré bity na pinoch 20, 21, 22, 23 (Maska 0xF posunutá o 20 doľava)
    GPIO_PortClear(LCD_D4_GPIO, 0xF << LCD_D4_GPIO_PIN);
    // Nastav nové bity
    GPIO_PortSet(LCD_D4_GPIO, upper << LCD_D4_GPIO_PIN);

    // TODO: Create falling edge on the E pin
    GPIO_PinWrite(LCD_E_GPIO, LCD_E_GPIO_PIN, 1);
    LCD_Delay(LCD_DATA_DELAY_MS);
    GPIO_PinWrite(LCD_E_GPIO, LCD_E_GPIO_PIN, 0);
    LCD_Delay(LCD_DATA_DELAY_MS);

    // TODO: Set D7-D4 pins to the lower order bits of the transfered data.
    uint8_t lower = data & 0xF;

    // Znova vymaž a nastav dolné 4 bity
    GPIO_PortClear(LCD_D4_GPIO, 0xF << LCD_D4_GPIO_PIN);
    GPIO_PortSet(LCD_D4_GPIO, lower << LCD_D4_GPIO_PIN);

    // TODO: Create falling edge on the E pin
    GPIO_PinWrite(LCD_E_GPIO, LCD_E_GPIO_PIN, 1);
    LCD_Delay(LCD_DATA_DELAY_MS);
    GPIO_PinWrite(LCD_E_GPIO, LCD_E_GPIO_PIN, 0);
    LCD_Delay(LCD_DATA_DELAY_MS);
}

void LCD_Delay(uint32_t ms) {
    SDK_DelayAtLeastUs(ms * 1000U, SystemCoreClock);
}

void LCD_Init() {
    SystemCoreClockUpdate();
    LCD_Delay(LCD_START_UP_DELAY_MS);
    LCD_Send(0x33, LCD_COMMAND);
    LCD_Delay(LCD_INIT_DELAY_MS);
    LCD_Send(0x32, LCD_COMMAND);
    LCD_Delay(LCD_INIT_DELAY_MS);
    LCD_Send(LCD_MODE_4BITS, LCD_COMMAND);
    LCD_Send(LCD_CONTROL | LCD_CONTROL_DISPLAY_ON, LCD_COMMAND);
    LCD_Clear();
}

void LCD_Clear(void) {
    LCD_Send(LCD_COMMAND_CLEAR, LCD_COMMAND);
    LCD_Delay(LCD_HOME_CMD_DELAY_MS); // Clear often requires a bit more time
}

void LCD_Print(char* string) {
    int i = 0;
    while (string[i] != '\0') {
        LCD_Send((uint8_t)string[i++], LCD_CHAR);
    }
}

void LCD_SetPosition(uint8_t x, uint8_t y) {
    uint8_t address = (y * 0x40) + x;
    LCD_Send(0x80 | address, LCD_COMMAND);
}
