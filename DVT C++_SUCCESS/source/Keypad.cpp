#include <stdio.h>
#include "LPC55S16.h"
#include "Keypad.h"


Keys KEY;

/*************************************************************************************

	1. Function     : void Keypad_Init()
	2. Purpose	    : This function is used to initialize the row and column pins to the GPIO configuration and direction.
	3. Input 		: none
	4. Output		: void

*************************************************************************************/

void Keypad_Init()
{
	/******************************ENABLE_CLOCK_FOR_GPIO_AND_IOCON***************/

	/*********************************************************************************/


	/******************************COLUMN*******************************************/

	SYSCON->AHBCLKCTRLSET[0]|= (1 << 0);       //Enable clock CLOCK_EnableClock(kCLOCK_Iocon)
	SYSCON->AHBCLKCTRLSET[0]|= (1<<13);
	SYSCON->AHBCLKCTRLSET[0]|= (1<<14);        //Enable the Clock for GPIO0
	SYSCON->AHBCLKCTRLSET[0]|= (1<<15);        //Enable the Clock for GPIO1
	SYSCON->AHBCLKCTRLSET[0]|= (1 << 0);       //Enable clock CLOCK_EnableClock(kCLOCK_Iocon)

	IOCON->PIO[1][0]=0x120;                            //[DIGITMODE=1]
	IOCON->PIO[1][3]=0x120;                            //[DIGITMODE=1]
	IOCON->PIO[1][8]=0x120;                            //[DIGITMODE=1]
	IOCON->PIO[1][31]=0x120;                            //[DIGITMODE=1]

	GPIO->DIR[1]&=~(1<<0);                                //Set as Input  of Row 1
	GPIO->DIR[1]&=~(1<<3);                                //Set as Input of Row  2
	GPIO->DIR[1]&=~(1<<8);                                //Set as Input of Row  3
	GPIO->DIR[1]&=~(1<<31);                                    //Set as Output of Column  4
			    //Set as Input of Row  4

	 IOCON->PIO[0][7]=0X100;                            //[DIGITMODE=1]
	 IOCON->PIO[0][27]=0X100;                            //[DIGITMODE=1]
	 IOCON->PIO[0][28]=0X100;                            //[DIGITMODE=1]
	 IOCON->PIO[0][29]=0X100;                            //[DIGITMODE=1]


	 GPIO->DIR[0]|=1<<7;                                  //Set as Output of Column  1
	 GPIO->DIR[0]|=1<<27;                                  //Set as Output of Column  2
	 GPIO->DIR[0]|=1<<28;                                  //Set as Output of Column  3
	 GPIO->DIR[0]|=1<<29;                                  //Set as Output of Column  4

	GPIO->CLR[0]|=1<<7;                                  //Set as Output of Column  1
	GPIO->CLR[0]|=1<<27;                                  //Set as Output of Column  2
	GPIO->CLR[0]|=1<<28;                                  //Set as Output of Column  3
	GPIO->CLR[0]|=1<<29;


	/********************************************************************************/
}


/*************************************************************************************

    1. Function     : void keypad_function()
    2. Purpose      : This function scans the keypad by sequentially driving the columns low and
                      checking the rows for key presses. It debounces the keypress and
                      updates the key value based on the detected key.
    3. Input        : None
    4. Output       : None

*************************************************************************************/

void keypad_function()
{
	if(KEY.counter)
	   KEY.counter--;

	GPIO->SET[0]|=(Column1|Column2|Column3|Column4);
	if(!KEY.on_flag)
	{
		GPIO->CLR[0]|=Column1;
		GPIO->SET[0]|=Column2|Column3|Column4;
	}

	if(!(KEY_SC_PIN & (Row1)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row2)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row3)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row4)))
	{
		KEY.on_flag=1;
		KEY.scan=(KEY_PORT_SCAN);
	}


	if(!KEY.on_flag)
	GPIO->SET[0]|=(Column1|Column2|Column3|Column4);
	if(!KEY.on_flag)
	{
	// PRINTF("COLUMN 2. \r\n");
	GPIO->CLR[0]|=Column2;
	GPIO->SET[0]|=Column1|Column3|Column4;
	}

	if(!(KEY_SC_PIN & (Row1)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row2)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row3)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

//	if(!(KEY_SC_PIN & (Row4)))
//	{
//	keyon=1;
//	key_scan_1=(KEY_PORT_SCAN);
//	}


	if(!KEY.on_flag)
	GPIO->SET[0]|=(Column1|Column2|Column3|Column4);
	if(!KEY.on_flag)
	{
	// PRINTF("COLUMN 2. \r\n");
	GPIO->CLR[0]|=Column3;
	GPIO->SET[0]|=Column1|Column2|Column4;
	}

	if(!(KEY_SC_PIN & (Row1)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row2)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row3)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

//	if(!(KEY_SC_PIN & (Row4)))
//	{
//	keyon=1;
//	key_scan_1=(KEY_PORT_SCAN);
//	}


	if(!KEY.on_flag)
	GPIO->SET[0]|=(Column1|Column2|Column3|Column4);
	if(!KEY.on_flag)
	{
	// PRINTF("COLUMN 2. \r\n");
	GPIO->CLR[0]|=Column4;
	GPIO->SET[0]|=Column1|Column2|Column3;
	}

	if(!(KEY_SC_PIN & (Row1)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row2)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}

	if(!(KEY_SC_PIN & (Row3)))
	{
	KEY.on_flag=1;
	KEY.scan=(KEY_PORT_SCAN);
	}
	///////////
	if(!KEY.on_flag)
	{
		GPIO->SET[0]|=(Column1|Column2|Column3|Column4);
	}
	if(!KEY.on_flag)
	{
		// PRINTF("COLUMN 2. \r\n");
		GPIO->CLR[0]|=Column1|Column2;
		GPIO->SET[0]|=Column3|Column4;
	}
	if(! (KEY_SC_PIN & (Row3)) )
	{
		KEY.on_flag=1;
		KEY.scan=(KEY_PORT_SCAN);
	}
	//////////


//	if(!(KEY_SC_PIN & (Row4)))
//	{
//	keyon=1;
//	key_scan_1=(KEY_PORT_SCAN);
//	}


	if(KEY.on_flag  &&  !KEY.counter)
	{
		//PRINTF("Before pressing. \r\n");
		KEY.count1++;
		KEY.counter=5;                               //It allows 5 miliseond ones to load the value

			if(KEY.count1>3)                               // 20 milisecond status checking allowed the button to do an operation
			{
				//PRINTF("After  pressing. \r\n");
				KEY.count1=0;
				KEY.value=KEY.scan;
			}
	}

	else if(!KEY.on_flag && !KEY.counter)
	{
		//PRINTF("KEY VALUE. \r\n");
		KEY.count2++;
		KEY.counter=10;
		KEY.count1=0;
			if(KEY.count2>5)              		 //  60 miliseconds to wait for execution of an function.
			{
				//PRINTF("KEY VALUE. \r\n");
				KEY.count2=0;
				KEY.value=0;
			}
	}
	KEY.on_flag=0;
}
