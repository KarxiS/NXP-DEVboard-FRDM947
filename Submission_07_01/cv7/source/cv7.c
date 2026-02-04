/**
 * @file    SEMINAR 07
 * @brief   Application entry point.
 */
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
/* TODO: insert other include files here. */
#include "utils.h"
//#include "fsl_common.h"
/* TODO: insert other definitions and declarations here. */


// Just a help function
static void wait(int t){
	SDK_DelayAtLeastUs( t * 1000 , CLOCK_GetFreq(kCLOCK_CoreSysClk));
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

    // Know you started correctly
    PRINTF("Hello World\r\n");

    // This will check the peripheral is found
	// Needs sh1106_send to work
    i2c_scan();

    PRINTF("Scan done\r\n");

	///////////////////////////////////
	//       TASK 1
	///////////////////////////////////
	// Uncomment to work with

	// Needs SH1106_C, and CA
     sh1106_init();

     //sh1106_slow_fill();
     //sh1106_slow_clear();
     //PRINTF("Task 1 completed\r\n");

	///////////////////////////////////
	//       TASK 2
	///////////////////////////////////
	// Uncomment to work with

	 sh1106_slow_fill();
     sh1106_fast_clear();
     PRINTF("Task 2 completed\r\n");

	///////////////////////////////////
	//       HOMEWORK
	///////////////////////////////////
     sh1106_test_sequence();
     sh1106_fast_clear();
     sh1106_test_write();


    return 0 ;
}
