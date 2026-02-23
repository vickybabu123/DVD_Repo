/*
 * power_functions.cpp
 *
 *  Created on: 27-Jun-2025
 *      Author: Software4
 */
#include "power_functions.h"
#include "Driver_ADC.h"
#include "segment_header.h"
#include "DRV_8411.h"
#include "SPI.h"
#include  "sound.h"
#include "Driver_Timer.h"
#include "battery_24600.h"
#include "IO_EXPANDER_TCA9535.h"
#include "alarm_functions.h"

uint16_t device_on_flag;
uint16_t confirm_count;
uint16_t power_off_count;
uint16_t power_ADC_value;

void power_off_screen();
void reset_variable();
void self_test();

void off_full_screen();
void akas_intro();
void power_status();

void power_status()
{
	 myBattery.updatePowerSource();


	power_ADC_value=ADC_read(ADC_CH_SD_POT);
//		    	print_number(power_ADC_value,4,0,0,7);
//		    	delay_ms(200);

		    	if(power_ADC_value>2500)//3000
		    	{
		    		confirm_count++;

		    		if(confirm_count>5)
		    		{
		    			confirm_count = 0;

		    			if(device_on_flag)
		    			{
		    				if(power_off_count>2000)
		    							{
		    					            off_full_screen();
											power_off_screen();
											off_full_screen();
											device_on_flag = 0;
											power_off_count=0;
											GPIO->SET[1]|=1<<2;
		    							}
		    			}
		    			else
		    			{
		    				device_on_flag = 1;
		    				akas_intro();
		    				reset_variable();
		    				power_off_count=0;
		    			}

		    		}
		    	}
		    	else
		    	{
		    		confirm_count = 0;
		    	}
}

void off_full_screen()
{
	//BATT_CE_EN

	B_LVL_1_RED_OFF();
	B_LVL_2_RED_OFF();
	B_LVL_3_RED_OFF();

	B_LVL_1_GREEN_OFF();
	B_LVL_2_GREEN_OFF();
	B_LVL_3_GREEN_OFF();
	B_LVL4_OFF();
	B_LVL5_OFF();

	myBattery.home_flag=false;
	LEG_OUTLINE_OFF();
	GPIO->CLR[0]|=1<<25;
	DRV_8411_off();
	sol_arr[0]=0; sol_arr[1]=0; sol_arr[2]=0;
	sol_arr[3]=0; sol_arr[4]=0; sol_arr[5]=0;
	DRV_8411_off();
	solei_config();

	ALL_KEYPAD_LED_OFF();
	SECS_OFF();
	MIN_OFF();
	R_RGB_RED_OFF();
	L_RGB_RED_OFF();
	THIGH_RED_OFF();
	SYS_OFF();
	DIA_OFF();
	SLASH_OFF();
	COLON_OFF();
	R_RGB_GREEN_OFF();
	L_RGB_GREEN_OFF();

	CALF_RED_OFF();
	CALF_WHITE_OFF();
	THIGH_WHITE_OFF();
	THIGH_RED_OFF();
	FOOT_WHITE_OFF();

//	LEG_OUTLINE1_OFF();
//	LEG_OUTLINE2_OFF();

	PRESSURE_OFF();
	HOUR_OFF();
	HH_MIN_OFF();

	TIME_OFF();


//	B_LVL_5_GREEN_OFF();
//	B_LVL_3_GREEN_OFF();
//	B_LVL_2_GREEN_OFF();
//	BATTERY_OFF();
	TARGET_OFF();
	ELAPSED_OFF();
	BATT_LOW_OFF();


//	KEY_THIGH_LED_OFF();
//	KEY_FOOT_LED_OFF();
//	KEY_CALF_LED_OFF();

	KEY_VOL_OFF(vol_lvl[3]);
	KEY_VOL_OFF(vol_lvl[4]);
	KEY_VOL_OFF(vol_lvl[2]);
	KEY_VOL_OFF(vol_lvl[1]);
	KEY_VOL_OFF(vol_lvl[0]);

	print_string(1,"   ");
	print_string(4,"   ");
	print_string(7,"  ");
	print_string(9,"  ");


}

void akas_intro()
{
	FAST_CHARGE_DISABLE();
	CONFIG_TCA9535();

	beep(2);
	delay_ms(200);
	// beep(6);delay_ms(200);
	print_string(1,"DVt");
	print_string(4,"111");

	print_string(7,"  ");
	print_string(9,"  ");

	delay_ms(200);
	print_string(7,"  ");
	print_string(9," A");
	delay_ms(200);
	print_string(7,"  ");
	print_string(9,"AK");
	delay_ms(200);
	print_string(7," A");
	print_string(9,"KA");
	delay_ms(200);
	print_string(7,"AK");
	print_string(9,"AS");
	delay_ms(1000);
	print_string(1,"   ");
	print_string(4,"   ");
	//ALL_KEYPAD_LED_ON();
	G_sound_level=0;
}

void reset_variable()
{

}



