#include "LPC55S16.h"
#include "Driver_Timer.h"
#include "Driver_ADC.h"
#include "Keypad.h"

#include "vibration_sensor.h"
#include "I2C_Driver.h"
#include "WF100D_Pressure_Sensor.h"
#include "segment_header.h"
#include  "sound.h"
#include "battery_24600.h"
//#include "driver_RTC.h"
#include "EXTERNAL_RTC.h"
#include "IO_EXPANDER_TCA9535.h"

void GPIO_Init(void);
void peripheral_init(void);
void init_hx710b();
extern void DRV_8411_init();
extern void spi_config(void);
void reset_variable();

void peripheral_init(void)
{
	Timer0_Init();
	Timer1_Init();
	Timer2_Init();
	Timer3_Init();
	GPIO_Init();
	Keypad_Init();
	DRV_8411_init();
	init_pressure_sensor();
	spi_config();
	buzzer_pwm();
	//buzzer_init();
	vibSensor.init();
	LPADC_Init(BAT_SENSE_ADC);
	LPADC_Init(ADC_CH_SD_POT);
	myBattery.initialization();
	i2c_Init_2(I2C_SPEED_100_2);
	init_IO_TCA9535();
	LPADC_Init(ADC_CH_PLUNGER_POT);
	//Timer3_Init();
}

void GPIO_Init(void)
{
	SYSCON->AHBCLKCTRLSET[0]|= (1 << 0);       //Enable clock CLOCK_EnableClock(kCLOCK_Iocon)
	SYSCON->AHBCLKCTRLSET[0]|= (1<<13);
	SYSCON->AHBCLKCTRLSET[0]|= (1<<14);        //Enable the Clock for GPIO0
	SYSCON->AHBCLKCTRLSET[0]|= (1<<15);        //Enable the Clock for GPIO1



	/************************** 7-Seg SUPPLY & GROUND **************************************/

		for(int pin=10;pin<=25;pin++)  //DL_0-DL_7  // DM_0-DM_7
		{
			IOCON->PIO[1][pin]=0X100;
			GPIO->DIR[1]|=1<<pin;
			GPIO->CLR[1]|=1<<pin;
		}

		for(int pin=17;pin<=23;pin++)  //DM_8 - DM_14
			{
				IOCON->PIO[0][pin]=0X100;
				GPIO->DIR[0]|=1<<pin;
				GPIO->CLR[0]|=1<<pin;
			}

	/*********************** Latch Enable PIN ************************************/

		//Enable PIN
		IOCON->PIO[0][6]=0X100;       		//Latch - 1
		GPIO->DIR[0]|=1<<6;
		GPIO->CLR[0]|=1<<6;

		//Enable PIN
		IOCON->PIO[0][4]=0X100;       		//Latch - 2
		GPIO->DIR[0]|=1<<4;
		GPIO->CLR[0]|=1<<4;

		//Enable PIN
		IOCON->PIO[0][3]=0X100;       		//Latch - 3
		GPIO->DIR[0]|=1<<3;
		GPIO->CLR[0]|=1<<3;

		//Enable PIN
		IOCON->PIO[0][2]=0X100;       		//Latch - 4
		GPIO->DIR[0]|=1<<2;
		GPIO->CLR[0]|=1<<2;

		//Enable PIN
		IOCON->PIO[0][1]=0X100;       		//Latch - 5
		GPIO->DIR[0]|=1<<1;
		GPIO->CLR[0]|=1<<1;

		//Enable PIN
		IOCON->PIO[0][0]=0X100;       		//Latch - 6
		GPIO->DIR[0]|=1<<0;
		GPIO->CLR[0]|=1<<0;


		//////////////////////////////////////
		// alarm led
		IOCON->PIO[0][26]=0X100; // red
		GPIO->DIR[0]|=1<<26;
		GPIO->CLR[0]|=1<<26;

		IOCON->PIO[0][25]=0X100;  // green
		GPIO->DIR[0]|=1<<25;
		GPIO->CLR[0]|=1<<25;

}

