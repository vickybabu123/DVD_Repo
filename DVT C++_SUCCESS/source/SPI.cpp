//#include "chip.h"
#include "SPI.h"
#include "fsl_clock.h"
#include "fsl_reset.h"

uint16_t spi_data;


void spi_tx(uint16_t data);
uint8_t sol_arr[30];

extern void delay();

/*************************************************************************************

	1. Function : spi_config(void) 
	2. Purpose	:	Function to configure the SPI communication.
	3. Input 		:	void
	4. Output		:	void
	  
*************************************************************************************/
#define SOL_FAULT     30  // 0.30  DMCU
#define MOTOR_SDO	  25  // 1.25
#define MOTOR_nSCS    26  // 1.26
#define MOTOR_SCLK    23  // 1.23
#define MOTOR_SDI     24  // 1.24
#define SOL_SLEEP     29  // 0.29  DMCU



void spi_config(void)
{
//	RESET_PeripheralReset(kFC2_RST_SHIFT_RSTn);
		CLOCK_AttachClk(kMAIN_CLK_to_FLEXCOMM0);     //Flexcomm 2 initialization
		RESET_PeripheralReset(kFC0_RST_SHIFT_RSTn);

	/**********************Master Intialization *************************************************/
		SYSCON->AHBCLKCTRLSET[1]|=1<<11;			//Enables the clock for the Flexcomm 0

		IOCON->PIO[1][4]|=(0x01|0x20|0x100);		//SCK, enable pullup,Digit_mode //PIO[0][7]
		IOCON->PIO[1][7]|=(0x01|0x20|0x100);	    //Chip select- SSEL0,Digit_mode
		IOCON->PIO[1][5]|=(0x01|0x20|0x100);		//MOSI,Digit_mode               //PIO[0][8]

		FLEXCOMM0->PSELID =0x2; 			            //SPI selection
		SPI0->DIV = SPI_DIV_DIVVAL(2);              //fclK(12Mhz)/23(divval)  // divval = ((srcClock_Hz* 10U) / baudrate_Bps + 5U) / 10U - 1U;

		//srcClock_Hz=12Mhz,baudrate_Bps=500000U
		SPI0->CFG = 0x4;							//Master enable
		SPI0->FIFOCFG|=(0x1|0x10000);				//Enabled bits - ENABLETX,ENABLERX,EMPTYTX,EMPTYRX

		SPI0->FIFOTRIG|=(0X1|0X2);				    //Enabled bits - TXLVLENA,RXLVLENA
		SPI0->CFG |= 0X1;							//SPI enable
	/***********************************************************************************************/
}


/*************************************************************************************

	1. Function : spi_tx(unsigned char data) 
	2. Purpose	:	Function to transmit data through SPI communication.
	3. Input 		:	unsigned char data
	4. Output		:	void
	  
*************************************************************************************/

void spi_tx(uint16_t data)
{
	/* clear tx/rx errors and empty FIFOs */
		SPI0->FIFOCFG |=(0x30000);
		/* transmit if txFIFO is not full and data to receive does not exceed FIFO depth */
		if (((SPI0->FIFOSTAT & SPI_FIFOSTAT_TXNOTFULL_MASK) != 0U))
		{
			/* send data */
			SPI0->FIFOWR = ((1<<20)|data|(0xF<<24));
			//SPI_FIFOWR_LEN(dataWidth) //data length- 8 bit(0t0 7)
		}

}

void solei_config(void)
{
	uint8_t loop_cnt=0;
	uint8_t data=0,data1=0,data2=0,data3=0,data4=0,data5=0,data6=0,data7=0,data8=0;
	for(loop_cnt=0;loop_cnt<20;loop_cnt++)
	{
		if(loop_cnt%2)
			{
			 if(loop_cnt<8)
				 {
				 	 data|=(sol_arr[loop_cnt/2]<<loop_cnt);
				 	 data3|=(sol_arr[(loop_cnt/2)+10]<<loop_cnt);
				 	 data6|=(sol_arr[(loop_cnt/2)+20]<<loop_cnt);
				 }
			 else if(loop_cnt<16)
				 {
				 	 data1|=(sol_arr[loop_cnt/2]<<(loop_cnt-8));
				 	 data4|=(sol_arr[(loop_cnt/2)+10]<<(loop_cnt-8));
				 	 data7|=(sol_arr[(loop_cnt/2)+20]<<(loop_cnt-8));
				 }
				 else
				 {
					 data2|=(sol_arr[loop_cnt/2]<<(loop_cnt-16));
					 data5|=(sol_arr[(loop_cnt/2)+10]<<(loop_cnt-16));
					 data8|=(sol_arr[(loop_cnt/2)+20]<<(loop_cnt-16));
				 }


			}
	}
	/**************************DRV1-General********************/
//	LPC_IOCON->p[1][21]=0x00;
//	LPC_GPIO1->DIR  |= 1 << 21;
//	LPC_GPIO1->CLR  |= 1 << 21;
//	LPC_IOCON->p[2][23]=0x00;
//	LPC_GPIO2->DIR  |= 1 << 23;
//	LPC_GPIO2->CLR  |= 1 << 23;
//	LPC_IOCON->p[0][16]|=2<<0 ;			//CS
//	LPC_IOCON->p[0][16]  &=~(3<<3);
//	delay(100);

	spi_tx(0x071B); //configuration register
	delay();
	spi_tx((0x08<<8)|((data&0xff)<<0)); //Operation control 1 register
	delay();
	spi_tx((0x09<<8)|((data1&0xff)<<0)); //Operation control 2 register
	delay();
	spi_tx((0x0A<<8)|((data2&0xff)<<0)); //Operation control 2 register
	delay();

}


/***************************soleinoid driver*************************

DRV1-General pin control -->  sol_arr[0]-sol_arr[9]

DRV2-General pin control -->  sol_arr[10]-sol_arr[19]

DRV3-Balance chamber pin control -->  sol_arr[20]-sol_arr[29]

*************************************************************************/
/*
 * S0	->	87
 * S1	->	86
 * S2	->	130
 * S3	->	188
 * S4	->	91
 * S5	->	39
 * S6	->	30
 * S7	->	99
 * S8	->	189
 * S9	->	N/A
 * S10	->	102
 * S11	->	100
 * S12	->	41
 * S13	->	43
 * S14	->	24b
 * S15	->	112
 * S16	->	24
 * S17	->	185
 * S18	->	26
 * S19	->	N/A
 * S20	->	34
 * S21	->	32
 * S22	->	33
 * S23	->	31
 * S24	->	37
 * S25	->	35
 * S26	->	36
 * S27	->	38
 * S28	->	N/A
 * S29	->	N/A
 * S30	->	N/A
 *
 */
/*****************************END OF THE FILE ************************************/

