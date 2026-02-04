/*
 * Copyright 2016-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    cv8.c
 * @brief   Application entry point.
 */
#include <stdio.h>
#include <math.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"

#define CTIMER_CLK_FREQ CLOCK_GetCTimerClkFreq(0U)
#define SAMPLES 90
#define PI 3.141592653f
#define PERIOD CTIMER0_MATCH_3_CHANNEL
#define BLINK_DURATION 50 // same reason as down
#define RAINBOW_SPEED 4 //added little configuration- for debug, led rgb went too fast

// Period ticks
static volatile uint32_t g_pulsePeriod = 0;
static int sine_wave[SAMPLES];
static volatile uint32_t intensity = 100;
static volatile uint32_t blink_count = 0;
static volatile uint32_t blink_timer = 0;
static volatile bool is_blinking = false;
static volatile bool blink_state = false;
static volatile uint32_t intensity_backup = 0;
static volatile bool pause = false;
static volatile uint32_t rainbow_counter = 0;

/* Create sine wave array */
static void create_sine(int *array) {
    for(int i = 0; i < SAMPLES; i++) {
        float sine_val = (sinf(2.0f * PI * i / SAMPLES) + 1.0f) / 2.0f;
        array[i] = (int)(sine_val * 10000);
    }
}

// Calculate duty cycle ticks
static void get_pulse_period(uint8_t dutyCyclePercent) {
    uint32_t clock_period = (CLOCK_GetCTimerClkFreq(0) / 2) / 10000;
    uint32_t period_in_pulses = clock_period * dutyCyclePercent / 100;
    g_pulsePeriod = period_in_pulses;
}

// Rainbow LED tick
static void do_hue_tick(int index) {

    // RED
    CTIMER_SetupPwmPeriod(
        CTIMER0,
        kCTIMER_Match_1,
        kCTIMER_Match_0,
        10000,
        sine_wave[index]*intensity/100,
        false
    );

    // GREEN
    uint32_t greenIndex = (index + 30) % 90;
    CTIMER_SetupPwmPeriod(
        CTIMER0,
        kCTIMER_Match_1,
        kCTIMER_Match_3,
        10000,
        sine_wave[greenIndex]*intensity/100,
        false
    );

    // BLUE
    uint32_t blueIndex = (index + 60) % 90;
    CTIMER_SetupPwmPeriod(
        CTIMER1,
        kCTIMER_Match_3,
        kCTIMER_Match_0,
        10000,
        sine_wave[blueIndex]*intensity/100,
        false
    );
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

    PRINTF("Hello World\r\n");
    PRINTF("UART a Rainbow LED\r\n");


    get_pulse_period(100);
    create_sine(sine_wave);


    CTIMER_StartTimer(CTIMER0_PERIPHERAL);
    CTIMER_StartTimer(CTIMER1_PERIPHERAL);

    lpuart_config_t config;
    LPUART_GetDefaultConfig(&config);
    config.baudRate_Bps = 115200;
    config.enableTx = true;
    config.enableRx = true;

    LPUART_Init(LPUART5, &config, CLOCK_GetLPFlexCommClkFreq(5U));
    volatile static int rainbowIndex = 0;

    /* Main loop */
    while(1) {
        // TASK 2
        uint8_t len = LPUART_GetRxFifoCount(LPUART5);

        if (len > 0) {
            uint8_t buffer[256];

            if (len >= 256) {
                len = 255;
            }

            LPUART_ReadBlocking(LPUART5, buffer, len);

            buffer[len] = 0;
            char firstChar = buffer[0];

            switch(firstChar) {
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    int digit = firstChar - '0';
                    if (digit > 0) {
                        if (!is_blinking) {
                            blink_count = digit;
                            blink_timer = BLINK_DURATION;
                            is_blinking = true;
                            blink_state = false;
                            intensity_backup = intensity;
                            intensity = 0;
                            PRINTF("Starting %d blinks\r\n", digit);
                        } else {
                            blink_count += digit;
                            PRINTF("Added %d blinks, total remaining: %d\r\n", digit, blink_count);
                        }
                    }
                    break;
                case '-':
                    intensity = (intensity >= 20) ? (intensity - 20) : 0;
                    if (is_blinking && blink_state == true) {
                        intensity_backup = intensity;
                    }
                    PRINTF("Intensity decreased\r\n");
                    break;
                case '+':
                    intensity = (intensity < 80) ? (intensity + 20) : 100;
                    if (is_blinking && blink_state == true) {
                        intensity_backup = intensity;
                    }
                    PRINTF("Intensity increased\r\n");
                    break;
                case 'r':
                    rainbowIndex = 0;
                    PRINTF("Rainbow reset\r\n");
                    break;
                case ' ':
                    pause = !pause;
                    PRINTF("Pause toggled\r\n");
                    break;
                default:
                    PRINTF("Use 0-9, +, -, r, or space\r\n");
                    break;
            }

            PRINTF("Received: %s\r\n", buffer);
        }

        // TASK 2 - Part 2

        if (is_blinking) {
            blink_timer--;
            if (blink_timer == 0) {
                if (blink_state == false) {
                    intensity = intensity_backup;
                    blink_state = true;
                    blink_timer = BLINK_DURATION;
                    blink_count--;
                    PRINTF("%d\r\n", blink_count);
                } else {
                    if (blink_count > 0) {
                        intensity = 0;
                        blink_state = false;
                        blink_timer = BLINK_DURATION;
                        PRINTF("Blink OFF\r\n");
                    } else {
                        intensity = intensity_backup;
                        is_blinking = false;
                        PRINTF("Blinking finished\r\n");
                    }
                }
            }
        }

        do_hue_tick(rainbowIndex);

        if (!pause && !(is_blinking && blink_state == false)) {
            rainbow_counter++;
            if (rainbow_counter >= RAINBOW_SPEED) {
                rainbow_counter = 0;
                rainbowIndex++;
                if(rainbowIndex >= SAMPLES) {
                    rainbowIndex = 0;
                }
            }
        }

        // Delay 10ms cca
        SDK_DelayAtLeastUs(10000, CLOCK_GetCoreSysClkFreq());
    }

    return 0;
}
