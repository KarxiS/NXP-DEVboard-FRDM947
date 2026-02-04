#include <stdio.h>
#include <string.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_lpspi.h"
#include "bmp280.h"
#include "bmp280_defs.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define BMP_BUFFER_SIZE     64
#define SPI_BUFFER          64 

typedef enum {
    STATE_IDLE,         // Wait for header
    STATE_WAIT_CHAR,    // Wait for char (0x13)
    STATE_WAIT_SENSOR   // Send data (0x69)
} state_t;

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t bmp_rx[BMP_BUFFER_SIZE];
uint8_t bmp_tx[BMP_BUFFER_SIZE];

volatile uint8_t rx_buf[SPI_BUFFER];
volatile uint8_t tx_buf[SPI_BUFFER];

volatile uint8_t counter = 0;
volatile state_t state = STATE_IDLE;

// Cached temperature for ISR
volatile int32_t cached_temperature = 0; 

// Flags
volatile bool flag_ping = false;
volatile bool flag_char = false;
volatile bool flag_sensor = false;
volatile uint8_t received_char = 0;

struct bmp280_dev bmp;
lpspi_slave_handle_t slave_handle;
lpspi_transfer_t xfer;

/*******************************************************************************
 * BMP280 functions
 ******************************************************************************/
void delay_ms(uint32_t ms) {
    SDK_DelayAtLeastUs(ms * 1000, CLOCK_GetFreq(kCLOCK_CoreSysClk));
}

int8_t spi_write(uint8_t cs, uint8_t reg, uint8_t *data, uint16_t len) {
    if (len + 1 > BMP_BUFFER_SIZE) return 1;
    bmp_tx[0] = reg;
    memcpy(&bmp_tx[1], data, len);
    lpspi_transfer_t t = {
        .txData = bmp_tx, .rxData = bmp_rx, .dataSize = len + 1,
        .configFlags = kLPSPI_MasterPcsContinuous | kLPSPI_MasterPcs0
    };
    return LPSPI_MasterTransferBlocking(LPSPI0, &t) == kStatus_Success ? 0 : 1;
}

int8_t spi_read(uint8_t cs, uint8_t reg, uint8_t *data, uint16_t len) {
    if (len + 1 > BMP_BUFFER_SIZE) return 1;
    bmp_tx[0] = reg;
    memset(&bmp_tx[1], 0, len);
    lpspi_transfer_t t = {
        .txData = bmp_tx, .rxData = bmp_rx, .dataSize = len + 1,
        .configFlags = kLPSPI_MasterPcsContinuous | kLPSPI_MasterPcs0
    };
    if (LPSPI_MasterTransferBlocking(LPSPI0, &t) != kStatus_Success) return 1;
    memcpy(data, &bmp_rx[1], len);
    return 0;
}

void update_temperature(void) {
    struct bmp280_uncomp_data udata;
    int32_t temp32;
    if (bmp280_get_uncomp_data(&udata, &bmp) == BMP280_OK) {
        if (bmp280_get_comp_temp_32bit(&temp32, udata.uncomp_temp, &bmp) == BMP280_OK) {
            cached_temperature = temp32; 
        }
    }
}

/*******************************************************************************
 * SPI Slave Logic
 ******************************************************************************/
void prepare_transfer(size_t size) {
    xfer.txData = tx_buf;
    xfer.rxData = rx_buf;
    xfer.dataSize = size;
    xfer.configFlags = kLPSPI_SlavePcs0;
    LPSPI_SlaveTransferNonBlocking(LPSPI6, &slave_handle, &xfer);
}

void spi_callback(LPSPI_Type *base, lpspi_slave_handle_t *h, status_t s, void *u) {
    if (s == kStatus_Success) {
        switch (state) {
            case STATE_IDLE:
                // Handle header
                if (rx_buf[0] == 0x42) { // PING
                    counter++;
                    flag_ping = true;
                    
                    tx_buf[0] = counter;
                    prepare_transfer(1);
                } 
                else if (rx_buf[0] == 0x13) { // PUT CHAR
                    state = STATE_WAIT_CHAR;
                    tx_buf[0] = 0; 
                    prepare_transfer(1);
                } 
                else if (rx_buf[0] == 0x69) { // SENSOR
                    state = STATE_WAIT_SENSOR;
                    
                    // Load temp (4 bytes)
                    tx_buf[0] = (cached_temperature >> 24) & 0xFF;
                    tx_buf[1] = (cached_temperature >> 16) & 0xFF;
                    tx_buf[2] = (cached_temperature >> 8) & 0xFF;
                    tx_buf[3] = cached_temperature & 0xFF;
                    
                    prepare_transfer(4); 
                } 
                else {
                    // Unknown header
                    tx_buf[0] = counter;
                    prepare_transfer(1);
                }
                break;

            case STATE_WAIT_CHAR:
                received_char = rx_buf[0];
                flag_char = true;
                counter++;
                
                state = STATE_IDLE;
                tx_buf[0] = counter;
                prepare_transfer(1);
                break;

            case STATE_WAIT_SENSOR:
                flag_sensor = true;
                counter++;
                
                state = STATE_IDLE;
                tx_buf[0] = counter;
                prepare_transfer(1);
                break;
        }
    } else {
        // Error / Reset
        state = STATE_IDLE;
        tx_buf[0] = counter;
        prepare_transfer(1);
    }
}

/*******************************************************************************
 * Main
 ******************************************************************************/
int main(void) {
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    BOARD_InitDebugConsole();

    PRINTF("=== SPI Slave Homework (Ping, PutChar, Sensor) ===\r\n");

    // Init BMP280
    bmp.delay_ms = delay_ms;
    bmp.dev_id = 0;
    bmp.read = spi_read;
    bmp.write = spi_write;
    bmp.intf = BMP280_SPI_INTF;

    bmp280_init(&bmp);
    struct bmp280_config cfg;
    bmp280_get_config(&cfg, &bmp);
    cfg.filter = BMP280_FILTER_COEFF_2;
    cfg.os_temp = BMP280_OS_4X;
    cfg.os_pres = BMP280_OS_4X;
    cfg.odr = BMP280_ODR_125_MS;
    bmp280_set_config(&cfg, &bmp);
    bmp280_set_power_mode(BMP280_NORMAL_MODE, &bmp);

    delay_ms(100);
    update_temperature(); 

    // Init SPI Slave
    lpspi_slave_config_t scfg;
    LPSPI_SlaveGetDefaultConfig(&scfg);
    scfg.whichPcs = kLPSPI_Pcs0; 

    LPSPI_SlaveInit(LPSPI6, &scfg);
    LPSPI_SlaveTransferCreateHandle(LPSPI6, &slave_handle, spi_callback, NULL);

    // Initial transfer setup (load counter for first header)
    state = STATE_IDLE;
    tx_buf[0] = counter;
    prepare_transfer(1); 

    PRINTF("System Ready.\r\n");

    uint32_t tick = 0;

    while (1) {
        if (flag_ping) {
            flag_ping = false;
            PRINTF("[PING] Counter: %d\r\n", counter);
        }

        if (flag_char) {
            flag_char = false;
            PRINTF("[CHAR] Received: %c, Counter: %d\r\n", received_char, counter);
        }

        if (flag_sensor) {
            flag_sensor = false;
            PRINTF("[SENSOR] Sent: %ld.%ld C, Counter: %d\r\n", 
                   cached_temperature / 100, cached_temperature % 100, counter);
        }

        tick++;
        if (tick > 1000000) { 
            update_temperature();
            tick = 0;
        }
    }
}
