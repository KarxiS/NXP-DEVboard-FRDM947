/*
 * utils.c
 *
 *  Created for PV198 by MH
 *
 */

#include <string.h>
#include "peripherals.h"
#include "fsl_lpi2c.h"

#include "utils.h"
#include "5x7.h"

#define SIZE 132    // ! care here -> because the panel is offset, you need to start at column 2 !

////////////////////////////////////////////////
//
// Exercise library
//
////////////////////////////////////////////////

static void wait(int t);
static void sh1106_C(uint8_t a);
static void sh1106_CA(uint8_t a, uint8_t b);
static status_t sh1106_send(uint8_t control, uint8_t data);

// This init sequence is borrowed from Oli Kraus of u8g2 lib for Arduino displays
// You do not need to understand this sequence in full
// But look at the structure of the commands
void sh1106_init(void){

	  sh1106_C(0x0ae);		        /* display off */
	  sh1106_CA(0x0d5, 0x080);		/* clock divide ratio (0x00=1) and oscillator frequency (0x8) */
	  sh1106_CA(0x0a8, 0x03f);		/* multiplex ratio */
	  sh1106_CA(0x0d3, 0x000);		/* display offset */          // This offset doesn't help the +2 issue

	  sh1106_C(0x040);		        /* set display start line to 0 */

	  sh1106_CA(0x08d, 0x014);		/* [2] charge pump setting (p62): 0x014 enable, 0x010 disable, SSD1306 only, should be removed for SH1106 */
	  sh1106_CA(0x020, 0x000);		/* horizontal addressing mode */

	  sh1106_C(0x0a1);				/* segment remap a0/a1*/
	  sh1106_C(0x0c8);				/* c0: scan dir normal, c8: reverse */
	  sh1106_CA(0x0da, 0x012);		/* com pin HW config, sequential com pin config (bit 4), disable left/right remap (bit 5) */
	  sh1106_CA(0x081, 0x0cf); 		/* [2] set contrast control */
	  sh1106_CA(0x0d9, 0x0f1); 		/* [2] pre-charge period 0x022/f1*/
	  sh1106_CA(0x0db, 0x040); 		/* vcomh deselect level */

	  sh1106_C(0x02e);				/* Deactivate scroll */
	  sh1106_C(0x0a4);				/* output ram to display */
	  sh1106_C(0x0a6);				/* none inverted normal display mode */

	  sh1106_C(0x0af);   		    // TURN THE DISPLAY ON

	  wait(100);					// Wait a bit for the display to get ready, before sending other commands
	  	  	  	  	  	  	  	  	// This enforces it
}
//////////////////////////////////////////////////////////////////
// Finish the struct and use a proper function to send the data
//////////////////////////////////////////////////////////////////
static status_t sh1106_send(uint8_t control, uint8_t data) {
    lpi2c_master_transfer_t xfer = {0};
    uint8_t txbuf[2] = { control, data };
    xfer.data=txbuf;
    xfer.dataSize=2;
    xfer.direction=kLPI2C_Write;
    xfer.slaveAddress=SH1106_I2C_ADDRESS;
    xfer.flags=kLPI2C_TransferDefaultFlag;
    xfer.subaddress=0;
    xfer.subaddressSize=0;


    return LPI2C_MasterTransferBlocking(LP_FLEXCOMM3_PERIPHERAL, &xfer);
}

//////////////////////
// Finish the wrappers
//////////////////////

// Command byte
static void sh1106_C(uint8_t a){
	sh1106_send(0x00, a);
}

// Multi-command bytes
// Use two sends
static void sh1106_CA(uint8_t a, uint8_t b){
	sh1106_send(0x80, a);
	sh1106_send(0x00, b);


	//sh1106_C(a);
	//sh1106_C(b);

}

// Data byte
static void sh1106_D(uint8_t a){
	sh1106_send(0x40,a);
}

//////////////////////////////////////////////////////////////////
// Feedback functions - not commented on purpose
//////////////////////////////////////////////////////////////////
void sh1106_slow_fill(void){
	uint8_t val = 1;
    for(uint8_t page = 0; page < 8; page++){
        sh1106_C(0xB0 + page);  
        sh1106_C(0x02);          
        sh1106_C(0x10);        
        for(uint8_t col = 0; col < SIZE; col++){
            sh1106_D(val << (col % 8));
        }
    }
}
// Feedback function
void sh1106_slow_clear(void){
    for(uint8_t page = 0; page < 8; page++){
        sh1106_C(0xB0 + page);  
        sh1106_C(0x00);       
        sh1106_C(0x10);        
        for(uint8_t col = 0; col < SIZE; col++){
            sh1106_D(0x00);
        }
    }
}
// Feedback function
void i2c_scan() {
	// SENDS A NOP if send() is done correctly - works without wrappers
	status_t status = sh1106_send(0x00, 0xE3);

	if (status != kStatus_Success) {
		PRINTF("I HAVE FAILED\r\n");
	} else {
		PRINTF("\r\n\r\nDevice connected\r\n");
	}
}
////////////////////////////////////////////////////////////////////

// Task 2

////////////////////////////////////////////
// Finish the buffered send
////////////////////////////////////////////
static status_t sh1106_send_buffer(uint8_t *buf, int size) {
    lpi2c_master_transfer_t xfer = {0};

    uint8_t txbuf[SIZE] = { 0x40 };
    memcpy(&txbuf[1],buf,size);
    xfer.data=txbuf;
    xfer.dataSize=SIZE +1 ;
    xfer.direction=kLPI2C_Write;
    xfer.slaveAddress=SH1106_I2C_ADDRESS;
    xfer.flags=kLPI2C_TransferDefaultFlag;
    xfer.subaddress=0;
    xfer.subaddressSize=0;
	
    return LPI2C_MasterTransferBlocking(LP_FLEXCOMM3_PERIPHERAL, &xfer);
}


// Feedback function for buffered send
// Have the peripheral at 12500 Hz to see the stark difference
void sh1106_fast_clear(){
	uint8_t buf[SIZE] = {0};
	for (uint8_t i=0; i < 8; i++){
	    sh1106_C(0xB0 | i);   
	    sh1106_C(0x10);       
	    sh1106_C(0x00);       

		sh1106_send_buffer(buf, SIZE);
	}
}

///////////////////////////////////////////////////

//          Homework functions

//////////////////////////////////////////////////


// Commands 1 & 2
// column is then auto incremented per data sent
static void set_column(uint8_t x){
	// send HI, then LO -> address has to be split into TWO commands
	// decimal column 100 -> 0110 0100 so we send HI address 0110 and LO address 0100
	uint8_t high = x>>4 & 0x0F;
	uint8_t low = x & 0x0F;
	// FIX ME
    sh1106_CA(0x10 | high, 0x00 | low);
														    // you then correctly mask it as per commands 1 & 2
}

// Command 12 - set page address
// -> careful, command 4 sets which line is TOP, not the actual line
static void set_line(uint8_t y){
	// FIX ME
	sh1106_C(0xB0|y);
}

// Get the proper font column
// font5x7 from 5x7.h
// prepared for ease of use
// copies exactly 5 columns into the buf pointer
static void get_letter(uint8_t c, uint8_t *buf){
	memcpy(buf, &font5x7[c*5], 5);
}


////////////////////////////////////////////
// String sender
////////////////////////////////////////////
static void send_string(char *str, uint8_t *buf){

	// PROPERLY FILL THE BUFFER WITH THE PROVIDED STRING and get_letter
	uint64_t buf_pos = 0;
	for (int i = 0; i<strlen(str); i++) {
		uint8_t letter[5];
	    get_letter(str[i], letter);

	    for (int j = 0; j < 5; j++) {
			if (buf_pos < SIZE) {
				buf[buf_pos] = letter[j];
			}
			buf_pos++;
	    }



	}
	for (int i = buf_pos; i<SIZE;i++){ //beacuse we send in test empty string third line
		 buf[buf_pos] = 0x00;
		 buf_pos++;
	}
	
	sh1106_send_buffer(buf, SIZE);
}

////////////////////////////////////////////
// Feedback function
// Needs line, column adn buffer sender
////////////////////////////////////////////
void sh1106_test_sequence(){

	uint8_t buf[SIZE];

	for (uint8_t i = 0; i < 8; i++){
	set_line(i);
	set_column(2);

	for (uint8_t j = 0; j < SIZE; j++){
	buf[j] = (j % 16);
	}
	sh1106_send_buffer(buf, SIZE);
}
}
/////////////////////////////////////////
//
//   Text on display
//
//	    -  The final step
//      -  If everything works as expected you can play around with the text
//
/////////////////////////////////////////

void sh1106_test_write(){

	// Line buffer
	uint8_t buf[SIZE] = {0};


	set_line(2);
	set_column(2);
	send_string("I love PV198", buf);

	set_line(3);
	set_column(2);
	send_string("Very, very much", buf);

	set_line(4);
	set_column(2);
	send_string("", buf);

	set_line(5);
	set_column(2);
	send_string("      :-))))))", buf);

}


static void wait(int t){
	SDK_DelayAtLeastUs( t * 1000 , CLOCK_GetFreq(kCLOCK_CoreSysClk));
}






