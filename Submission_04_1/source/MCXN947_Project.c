/*
 *
 * PV198 Onechip Controllers
 * PWM exercise
 *
 */
#include <math.h>
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"

#define CTIMER_CLK_FREQ CLOCK_GetCTimerClkFreq(0U)
#define SAMPLES 90
#define PI 3.141592653f
#define PERIOD CTIMER0_MATCH_3_CHANNEL
// Period ticks
static volatile uint32_t g_pulsePeriod=0;
static int sine_wave[SAMPLES];


/* You may create the homework array with this
   you may use floats and math.h
   you can change SAMPLES for your ideal step size */
static void create_sine(int *array) {
    for(int i = 0; i < SAMPLES; i++) {

        float sine_val = (sinf(2.0f * PI * i / SAMPLES) + 1.0f) / 2.0f;
        array[i] = (int)(sine_val *10000 );
    }
}

// Calculate duty cycle ticks
static void get_pulse_period(uint8_t dutyCyclePercent){
	uint32_t clock_period = (CLOCK_GetCTimerClkFreq(0) / 2) / CTIMER0_Match_0_config.matchValue;
	uint32_t period_in_pulses = clock_period * dutyCyclePercent / 100;
	g_pulsePeriod = period_in_pulses;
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

    GPIO_PinWrite(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PIN, 1);
    GPIO_PinWrite(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PIN, 1);
    GPIO_PinWrite(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PIN, 1);
	// Setup PWM period
    get_pulse_period(100);
    create_sine(sine_wave);
   /* CTIMER_SetupPwmPeriod(
            CTIMER0,
            kCTIMER_Match_3,
            kCTIMER_Match_0,
            CTIMER0_Match_3_config.matchValue, //alternativa , ak nemam definovany period hore vo variables- treba ale vzdy vacsiu periodu vybrat z matchov
            100,
            false
        );*/
    // Start the timer
    CTIMER_StartTimer(CTIMER0_PERIPHERAL);
    CTIMER_StartTimer(CTIMER1_PERIPHERAL);
	
	


    volatile static int i = 0;
    while(1) {
//////////////RED
    	CTIMER_SetupPwmPeriod(
    	        CTIMER0,
    	        kCTIMER_Match_1,
    	        kCTIMER_Match_0,
    	        10000,
    	        sine_wave[i], //ziadny posun
    	        false
    	    );
    	////////GREEN
    	uint32_t greenIndex = (i+30)%90; //posun o 120 na sinusovke, alebo o tretinu hodnot
    	CTIMER_SetupPwmPeriod(
    	    	        CTIMER0,
    	    	        kCTIMER_Match_1,
    	    	        kCTIMER_Match_3,
    	    	        10000,
    	    	        sine_wave[greenIndex],
    	    	        false
    	    	    );
    	///////////BLYUE
    	uint32_t blueIndex = (i+60)%90; //posun o 120 na sinusovke, alebo o tretinu hodnot
    	CTIMER_SetupPwmPeriod(
    	    	        CTIMER1,
    	    	        kCTIMER_Match_3,
    	    	        kCTIMER_Match_0,
    	    	        10000,
    	    	        sine_wave[blueIndex],
    	    	        false
    	    	    );

    	    i++;
    	    if(i >= SAMPLES) i = 0;

    	    // delay
    	    for(volatile uint32_t d = 0; d < 1000000; d++) {
    	        __asm volatile ("nop");
    	    }

    }
    return 0 ;
}
