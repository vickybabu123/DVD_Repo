#include "LPC55S16.h"

#ifndef __SPI_H__
#define __SPI_H__

#define CS_HIGH  	LPC_GPIO0->SET  |= 1<<16;   
#define CS_LOW 		LPC_GPIO0->CLR  |= 1<<16;

#define DATA_NOT_READY 	      (LPC_GPIO0->PIN & (1<<15)) == 1
#define DATA_READY 	      		(LPC_GPIO0->PIN & (1<<15)) == 0

#define BSY 	1<<4
#define TNF     1<<1
#define TFE     1<<0
#define RFF     1<<3
#define RNE     1<<2

extern uint8_t sol_arr[30];

void spi_config(void);
void spi_tx(uint16_t data );
//extern void delay(uint16_t count);
void solei_config(void);
#endif 

