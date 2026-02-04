#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_lpflexcomm.h"
#include "fsl_lpspi.h"

#include "bmp280.h"
#include "bmp280_defs.h"

#define BUFFER_SIZE 64
uint8_t masterRxBuffer[BUFFER_SIZE] = {0U};
uint8_t masterTxBuffer[BUFFER_SIZE] = {0U};

void delay_ms(uint32_t ms) {
    SDK_DelayAtLeastUs(ms * 1000, CLOCK_GetFreq(kCLOCK_CoreSysClk));
}

// TODO: Ensure the functions return zero on success and non-zero on failure.
//       reg_data = structure that holds data to be sent.
int8_t spi_write(uint8_t cs, uint8_t reg_addr, uint8_t *reg_data, uint16_t length) {
    // TODO: Check if data fits in the buffer.
	if (length+1>BUFFER_SIZE){
		return 1;
	}
    // TODO: Load data into the transfer buffer.
	masterTxBuffer[0]=reg_addr;

	for (uint16_t i = 0; i < length; i++) {
	        masterTxBuffer[i + 1] = reg_data[i];
	    }
    // TODO: Initialize the structure with buffers, set proper length and config flags (2 flags).
	lpspi_transfer_t transfer = {0};
	transfer.txData=masterTxBuffer;
	transfer.rxData=masterRxBuffer;
	transfer.dataSize=length+1;
	transfer.configFlags = kLPSPI_MasterPcsContinuous | kLPSPI_MasterPcs0;

    // TODO: Perform the blocking transfer via `LPSPI_MasterTransferBlocking` and return status.
	status_t status = LPSPI_MasterTransferBlocking(LPSPI0, &transfer);
	return status == kStatus_Success ? 0 : 2;

}

// TODO: Ensure the functions return zero on success and non-zero on failure.
//       reg_data = structure that should be filled with read data.
int8_t spi_read(uint8_t cs, uint8_t reg_addr, uint8_t *reg_data, uint16_t length) {
    if (length + 1 > BUFFER_SIZE || reg_data == NULL) {
        return 1;
    }

    // Set reg address with read bit (BMP280 expects MSB = 1 for read)
    masterTxBuffer[0] = reg_addr;

    

    // Clear RX buffer just to be sure
    memset(masterTxBuffer+1, 0, BUFFER_SIZE);

    lpspi_transfer_t transfer = {0};
    transfer.txData = masterTxBuffer;
    transfer.rxData = masterRxBuffer;
    transfer.dataSize = length + 1;
    transfer.configFlags = kLPSPI_MasterPcsContinuous | kLPSPI_MasterPcs0;

    status_t status = LPSPI_MasterTransferBlocking(LPSPI0, &transfer);
    if (status != kStatus_Success) {
        return 1;
    }

    // Copy from RX buffer, skipping dummy byte at [0]
    memcpy(reg_data, &masterRxBuffer[1], length);

    return 0;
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

    PRINTF("SPI seminar.\r\n");

    int8_t rslt;
	struct bmp280_dev bmp;
	struct bmp280_config conf;
	struct bmp280_uncomp_data ucomp_data;
	int32_t temp32;
	double temp;
	uint32_t pres32;
	double pres;

	bmp.delay_ms = delay_ms;
	bmp.dev_id = 0;
	bmp.read = spi_read;
	bmp.write = spi_write;
	bmp.intf = BMP280_SPI_INTF;

    // TODO: Debug why this init fails and fix the problem.
	rslt = bmp280_init(&bmp);
	PRINTF("bmp280_init status: %d\r\n", rslt);

	/* Always read the current settings before writing, especially when
	 * all the configuration is not modified
	 */
	rslt = bmp280_get_config(&conf, &bmp);
	PRINTF("bmp280_get_config status: %d\r\n", rslt);

    // HOMEWORK: Configure the sensor to read both temperature and pressure.
	/* Configuring the temperature oversampling, filter coefficient and output data rate */
	conf.filter = BMP280_FILTER_COEFF_2;
	/* Temperature oversampling set at 1x */
	conf.os_temp = BMP280_OS_4X;
    /* Pressure over sampling set at 1x  */
	conf.os_pres = BMP280_OS_4X;

	/* Setting the output data rate as 8HZ(125ms) */
	conf.odr = BMP280_ODR_125_MS;
	rslt = bmp280_set_config(&conf, &bmp);
	PRINTF("bmp280_set_config status: %d\r\n", rslt);

	/* Always set the power mode after setting the configuration */
	rslt = bmp280_set_power_mode(BMP280_NORMAL_MODE, &bmp);
	PRINTF(" bmp280_set_power_mode status: %d\r\n", rslt);

	while (1) {
		/* Sleep time between measurements = BMP280_ODR_125_MS */
		bmp.delay_ms(125);

		/* Reading the raw data from sensor */
		rslt = bmp280_get_uncomp_data(&ucomp_data, &bmp);

		if (rslt == BMP280_OK) {
			rslt = 0;

			/* Getting the 32 bit compensated temperature */
			rslt |= bmp280_get_comp_temp_32bit(&temp32, ucomp_data.uncomp_temp, &bmp);

			/* Getting the compensated temperature as floating point value */
			rslt |= bmp280_get_comp_temp_double(&temp, ucomp_data.uncomp_temp, &bmp);

			/*added pressure reading-and also doing OR operations to accumulate errors if they happen*/

			/* Getting the 32 bit compensated temperature */
			rslt |= bmp280_get_comp_pres_32bit(&pres32, ucomp_data.uncomp_press, &bmp);

			/* Getting the compensated temperature as floating point value */
			rslt |= bmp280_get_comp_pres_double(&pres, ucomp_data.uncomp_press, &bmp);

			if (rslt == BMP280_OK) {
				// PRINTF has problems with floats, so we use integers.
				PRINTF("TEMPERATURE\r\n");
				PRINTF("UT: %ld, T32: %ld, T: %d \r\n", ucomp_data.uncomp_temp, temp32, (int) temp);
				PRINTF("PRESSURE\r\n");
				PRINTF("UT: %ld, P32(pa): %ld, P(hPA): %d \r\n", ucomp_data.uncomp_press, pres32, ((int) pres)/100);
			} else {
				PRINTF("Error in data conversion.\r\n");
			}
		} else {
			PRINTF("Error in reading.\r\nStatus code: %d\r\n", rslt);
		}
	}

    return 0 ;
}
