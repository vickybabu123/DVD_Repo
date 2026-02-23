#include <SPI.h>
#include "LPC55S16.h"
#include "Driver_Timer.h"
#include "Keypad.h"
#include "segment_header.h"

#include "vibration_sensor.h"
#include "Inflation.h"
#include  "sound.h"
#include "power_functions.h"
#include "alarm_functions.h"
#include "battery_24600.h"
#include "WF100D_Pressure_Sensor.h"
//#include <Driver_HX711.h>

extern uint8_t strain_sec_count;

extern uint8_t edit_blink;
extern uint16_t edit_blink_counter;

uint16_t longpress;
uint16_t longedpress;
uint16_t lpress;



extern uint8_t temp_2;

uint16_t BZ_lvl;
extern uint8_t read_dly;
//uint8_t com_blk;
uint16_t blk_CNT;



//extern uint8_t run_stop;
extern uint8_t vol_lvl[6];
extern uint32_t LED_buff[50];
extern uint32_t LED_buff1[4];


extern uint32_t LED_ULN[50];

extern uint16_t disp_LSB[10];
extern uint16_t disp_MSB[10];

volatile uint16_t milli_time_delay=0;
volatile uint16_t micro_time_delay=0;
volatile uint16_t milli=0;
extern void segment_display_latch(void);

void sec_1_fun();
void milli_sec_1_fun();

volatile uint16_t on=0;

extern void DRV_8411_on();
extern void DRV_8411_off();

extern void theraphy_loop();

extern uint16_t dummy_counter;


extern uint8_t dutycycle_on;


extern uint8_t full_period;
extern uint8_t dynamic_on;

uint8_t milli_100_counter=0;
void _100_ms_fun();

int calculateCyclesFromSeconds(double seconds)
{
    const int frequencyHz = 96000000; // 96 MHz system clock
    if (seconds <= 0.0) return 0;
    return static_cast<int>(seconds * frequencyHz);
}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

void Timer0_Init(void)
{
	SYSCON->AHBCLKCTRLSET[1]|= 1<<26;       // Enables the clock for the Timer 0.
	SYSCON->CTIMERCLKSEL.CTIMERCLKSEL0	= 0x03;

	CTIMER0->CTCR	=	0x00;
	CTIMER0->TC		=	0x00;
	CTIMER0->PR		=	0x00;
	CTIMER0->PC		=	0x00;

	CTIMER0->MR[0]	 = MR0_VALUE;
	CTIMER0->MCR		|= 1U<<0;			// Interrupt on Match0 compare
	CTIMER0->MCR		|= 1U<<1;			// Reset timer on Match 0.
	CTIMER0->TCR		|= 1U<<1;			// Manually Reset Timer0
	CTIMER0->TCR		&= ~(1U<<1); 		// Stop resetting the timer.
	CTIMER0->IR			|= 0xFF;			// Clear MR0 interrupt flag

	NVIC_SetPriority(CTIMER0_IRQn, 2);
	NVIC_EnableIRQ(CTIMER0_IRQn);			// Enable timer interrupt
//	NVIC_SetPriority(CTIMER0_IRQn,4);		// Enable timer interrupt
	CTIMER0->TCR		|= 1<<0; 			// Start timer

}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

void Timer1_Init(void)
{

	SYSCON->AHBCLKCTRLSET[1]|= 1<<27;      			// Enables the clock for the Timer 1.
	SYSCON->CTIMERCLKSEL.CTIMERCLKSEL1 = 0x03;

	CTIMER1->CTCR	= 0x00;
	CTIMER1->TC		= 0x00;
	CTIMER1->PR		= 0x00;
	CTIMER1->PC		= 0x00;

	CTIMER1->MR[1] = MR1_VALUE;				 		// 149999999;
	CTIMER1->MCR	|= 1U<<3;						// Interrupt on Match1 compare
	CTIMER1->MCR	|= 1U<<4;						// Reset timer on Match 1.
	CTIMER1->TCR	|= 1U<<1;						// Manually Reset Timer1
	CTIMER1->TCR	&= ~(1U<<1); 					// Stop resetting the timer.
	CTIMER1->IR		|= 0xFF;						// Clear MR1 interrupt flag

	NVIC_SetPriority(CTIMER1_IRQn, 0);
	NVIC_EnableIRQ(CTIMER1_IRQn);					// Enable timer interrupt
	CTIMER1->TCR	|= 1<<0; 						// Start timer
	//MFB.Min_pulse=0;
}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

void Timer2_Init()
{

	SYSCON->AHBCLKCTRLSET[1] |= 1<<22;              // Enables the clock for the Timer 2.
	SYSCON->CTIMERCLKSEL.CTIMERCLKSEL2  = 0x03;

	CTIMER2->CTCR	= 0x00;
	CTIMER2->TC		= 0x00;
	CTIMER2->PR		= 0x00;
	CTIMER2->PC		= 0x00;

	CTIMER2->MR[2] = MR2_VALUE;					   // 149999999;
	CTIMER2->MCR	|= 1U<<6;					   // Interrupt on Match2 compare
	CTIMER2->MCR	|= 1U<<7;					   // Reset timer on Match 2.
	CTIMER2->TCR	|= 1U<<1;					   // Manually Reset Timer2
	CTIMER2->TCR	&= ~(1U<<1);  				   // Stop resetting the timer.
	CTIMER2->IR		|= 0xFF;				       // Clear MR2 interrupt flag

	NVIC_SetPriority(CTIMER2_IRQn,1);
	NVIC_EnableIRQ(CTIMER2_IRQn);				   // Enable timer interrupt
//  NVIC_SetPriority(CTIMER2_IRQn,2);			   // Enable timer interrupt
	CTIMER2->TCR	|= 1<<0; 					   // Start timer

}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

void Timer3_Init()
{

	SYSCON->AHBCLKCTRLSET[2] |= 1<<21;              // Enables the clock for the Timer 3.
	SYSCON->CTIMERCLKSEL.CTIMERCLKSEL3	= 0x03;

	CTIMER3->CTCR	= 0x00;
	CTIMER3->TC		= 0x00;
	CTIMER3->PR		= 0x00;
	CTIMER3->PC		= 0x00;

	CTIMER3->MR[3] = MR3_VALUE;                     // MR3_VALUE;//149999999;
	CTIMER3->MCR	|= 1U<<9;						// Interrupt on Match0 compare
	CTIMER3->MCR	|= 1U<<10;						// Reset timer on Match 3.
	CTIMER3->TCR	|= 1U<<1;						// Manually Reset Timer3
	CTIMER3->TCR	&= ~(1U<<1);  					// Stop resetting the timer.
	CTIMER3->IR		|= 0xFF;						// Clear MR3 interrupt flag

	NVIC_SetPriority(CTIMER3_IRQn, 3);
	NVIC_EnableIRQ(CTIMER3_IRQn);					// Enable timer interrupt

	CTIMER3->TCR	|= 1<<0; 					    // Start timer

}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

extern "C" void Timer_disable()
{
	NVIC_DisableIRQ(CTIMER1_IRQn);

}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

//void CTIMER0_IRQHandler(void)//REW_UP
//{
////	static uint8_t count=0;
//
////	if(CTIMER0->IR & 0x01)                   // MR0 interrupt
////		{
////			CTIMER0->IR|=1u<<0;
////		}
//}

extern "C" void CTIMER0_IRQHandler(void)
 {


	//static unsigned int count_1;
  if(CTIMER0->IR & 0x01)    			 // MR2 interrupt
   {
	  CTIMER0->IR|=1u<<0;

/* 1 milli SEC TIMER START*/
	  milli_sec_1_fun();

/* 1 milli  TIMER START*/
	  milli_100_counter++;
if(milli_100_counter >= 100)
	{
		_100_ms_fun();
		milli_100_counter=0;
	}

/* 1 SEC TIMER START*/
	    milli++;
	    if (milli >= 1000)
	    {
	        milli = 0;
	        sec_1_fun();
	    }



/* 1 SEC TIMER START*/
	 //segment_display_latch();
	     keypad_function();

   }

 }

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

extern "C" void CTIMER1_IRQHandler(void)
{
	if(CTIMER1->IR & 0x02)                   // MR1 interrupt
	{
		CTIMER1->IR|=1u<<1;
		//PULSE.setclr++;
		segment_display_latch();


	}
}


/*************************************************************************************
    1. Function     : void CTIMER2_IRQHandler()
    2. Purpose      : Timer interrupt service routine for **CTIMER2**. This function handles
                      the 30µs timing for generating clock pulses on **PD_SCK** and reading
                      the **DOUT** pin. It manages the clock transitions, data collection,
                      and resetting HX710 between reads.
    3. Input        : None
    4. Output       : None
*************************************************************************************/

extern "C" void CTIMER2_IRQHandler(void)
 {
	//static unsigned int count_1;
  if(CTIMER2->IR & 0x04)    			 // MR2 interrupt
   {
	  CTIMER2->IR|=1u<<2;
	 // HX711_handler();
//	  if(micro_time_delay)
//	  {
//		  micro_time_delay--;
//	  }
   }

 }

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

extern "C" void CTIMER3_IRQHandler(void)
{

	if(CTIMER3->IR & 0x08)     // MR3 interrupt
	{
		CTIMER3->IR|=1u<<3;

		if(micro_time_delay)
			  {
				  micro_time_delay--;
			  }

/*****************100usec count***************************************************/

	}

}

 void sec_1_fun()
 {
	 if(strain_sec_count)  strain_sec_count--;

	 if(Runtime.warn_beep_count)
	 {
		 Runtime.warn_beep_count--;
	 }
	 myBattery.BLINK++;
	 		  if( myBattery.BLINK>5) myBattery.BLINK=0;



	 		  Runtime.therapy_flag  = true;  // Set flag for 1-second task

	 		  //temp_2++;

	 		  if(Runtime.run_state) Runtime.el_sec_counter++;

	 		 if(Runtime.therapy_neutralise)Runtime.therapy_neutralise--;

	 		  if(dummy_counter)dummy_counter--;
	 		  if(alarm.stby_down)
	 		  {
	 			 alarm.stby_down--;
	 		  }

				if(alarm.btaldly)
				{
					alarm.btaldly--;
				}

	 		 Runtime.al_led_dly++;
	 		 if(Runtime.al_led_dly>4)Runtime.al_led_dly=0;

	 	 if(mute_count)
	 	 {
	 		 mute_count--;
	 	 }
	 	 else
	 		 {
	 		   MUTE_OFF();
	 		 }

	 	if(G_sound_light)
	 	{
	 		G_sound_light--;
	 	}

	 	if(WF_100D_press.wait_time)
	 	{
	 		WF_100D_press.wait_time--;
	 	}

 }
 void milli_sec_1_fun()
 {
	 if(milli_time_delay)
	 	  {
	 		  milli_time_delay--;
	 	  }
	 	  if(vibSensor.vibr_milli)
	 	  {
	 		  vibSensor.vibr_milli--;
	 	  }
	 	  if(read_dly)
	 	  {
	 		  read_dly--;
	 	  }



	 	 if(det_dis_dly)det_dis_dly--;



	 	blk_CNT++;
	 	if(blk_CNT>1000)
	 	{
	 		Runtime.com_blk=0;
	 		edit_blink=1;
	 	}
	 	else
	 	{
	 		Runtime.com_blk=1;
	 		edit_blink=0;
	 	}
	 	if(blk_CNT>1800)
	 		{
	 			blk_CNT=0;
	 		}

	 	edit_blink_counter++;
		if(1000<edit_blink_counter) // 1001 enable
		{
			edit_blink=0;
		}
		else                        // 0 disable
		{
			edit_blink=1;
		}

		if(edit_blink_counter>1800)
			{
			  edit_blink_counter=0;
			}

		if(longedpress)
		{
			longedpress--;
		}

		if(KEY.value)
		{
			//edit_blink_counter=0;

			longpress++;
			alarm.stby_down = alarm.stby_time[alarm.stby_ctime];//300;
		}
		else
		{
			longedpress=0;
			longpress=0;
		}

		if(longpress > 300)
		{
			longpress=250;
		}
		if(lpress)
		{
			lpress--;
		}

		if(power_ADC_value>2500)
		 {
			 power_off_count++;
		 }
		else
		{
			power_off_count=0;
		}
		if(Runtime.blink_control)
		{
			Runtime.blink_control--;
		}
		if(alarm_sound.count)
			{
				alarm_sound.count--;
			}

		alarm.al_led_blink++;
		if(alarm.al_led_blink>=200)alarm.al_led_blink=0;

//		if(G_Battery_err_ver)
//			{
//				G_Battery_err_ver--;
//			}

	/*	if(dutycycle_on)
		{
			if(on<=dynamic_on)
			{
				DRV_8411_on();
			}
			else
			{

				DRV_8411_off();
			}
			if(on>=full_period)
			{
				on=0;
			}
			on++;
								    //on++
		}*/
 }
 /****************************************************************************
 * Function Name :
 * Arguments     :
 * Return type   :
 * Description   :

 *****************************************************************************/
 void _100_ms_fun()
 {

	 if(myBattery.errorTransitionCount)
	 	{
		  myBattery.errorTransitionCount--;
	 	}

//	 if(Battery_stat_delay)//REW_UP
//	 	{
//	 	   Battery_stat_delay--;
//	 	}
//	 if(count)
//	 	{
//	 		count--;
//	 	}
//
//	 	if(soundcount)
//	 	{
//	 		soundcount--;
//	 	}

 }
