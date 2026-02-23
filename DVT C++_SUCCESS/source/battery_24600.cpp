/*
 * battery_24600.cpp
 *
 *  Created on: 24-May-2025
 *      Author: Software4
 */
#include "LPC55S16.h"
#include "battery_24600.h"
#include "math.h"
#include  "sound.h"
#include "segment_header.h"
#include "Driver_Timer.h"
#include "alarm_functions.h"
#include "menu_settings.h"
#include "Service_Settings.h"
#include "IO_EXPANDER_TCA9535.h"

extern uint16_t device_on_flag;

battery myBattery;
ADC_sampling sampled;

void battery::initialization(void)
{
	IOCON->PIO[1][26]=0X120;				   //(1<<4)|(1<<8);  					//4,8 func,digimode
	GPIO->DIR[1]&=~(1<<26);    				   //BAT_STAT   IP

	IOCON->PIO[1][27]=0X120;				   //(1<<4)|(1<<8);
	GPIO->DIR[1]&=~(1<<27);    				   //BAT_PG   IP

	IOCON->PIO[1][1]=0X100;				   //
	GPIO->DIR[1]|=(1<<1);    				   //BAT_CE
	GPIO->CLR[1]|=(1<<1);


	IOCON->PIO[1][2]=0X100;
	GPIO->DIR[1]|=1<<2;
	GPIO->CLR[1]|=1<<2;  // off trigger

//	IOCON->PIO[1][9]=0X120;
//	GPIO->DIR[1]&=~(1<<9);   // mains sense io

		IOCON->PIO[0][24]=0X120;
		GPIO->DIR[0]&=~(1<<24);   // mains sense io
}

void battery::updatePowerSource(void)
{
		 if(MAINS_PIN_READ)  //(MAINS_PIN)
			{
				pow_switch_cnt++;
				if(pow_switch_cnt>5)
				{
					BT_mode=false;
					pow_switch_cnt=5;
				}
			}
			else
			{
				BATT_CE_DIS
				BT_mode=true;
				BT_full=false;
				pow_switch_cnt=0;
			}


				if(prev_main_flag!=BT_mode)
				{
					mains_bat_swt_flag=1;
					prev_main_flag=BT_mode;

						if(!BT_mode)
						{

							BATT_CE_EN
							BLINK=0;
							MAINS_ON();
							beep(2);beep(1);beep(2);
						}
						else
						{
							BATT_CE_DIS
							MAINS_OFF();
							beep(2);beep(1);beep(2);
						}


				}
}

uint16_t ADC_sampling::ADC_bat_status(uint16_t Raw_val, uint16_t Data_diff,uint8_t samples)
{
	total_average=0;

			if(!current_pos)
			{
				for(count=0;count<samples;count++)
				{
					Raw_data[count]=Raw_val;
				}
				current_pos=samples-1;
				Err_flag=false;
				Fail_count=false;
				Sample_data=Raw_val;
			}
			else if((Raw_val>=Data_diff && Raw_val>(Raw_data[current_pos]-Data_diff) &&

			Raw_val<(Raw_data[current_pos]+Data_diff) )
						||	( Raw_val<=Data_diff && Raw_val>0 && Raw_val<(Raw_data[current_pos]+Data_diff) ))//Linerity checking with differences 100

			{

					for(count=0;count<samples-1;count++)
					{
						Raw_data[count]=Raw_data[count+1];//FIFO METHOD TO LOAD THE VALUES IN THE SAMPLING
					}

					Raw_data[current_pos]=Raw_val;     //ZEROTH POSITION TO LOAD THE SAMPLING VALUES


					for(count=0;count<samples;count++)
					{
						total_average+=Raw_data[count];  //AVERAGING THE 10 SAMPLE DATA
					}

					Sample_data=total_average/samples;    //DIVIDED BY 10 TO GET THE AVERAGE

						//bat_sample.Sample_data=(bat_sample.Sample_data/10)*10;
						Sample_data=Sample_data;
			}
			else
			{
				current_pos	=	0;
			}


			return Sample_data;
	}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

uint8_t battery::checkError(void)
{
	uint8_t STAT_pin=0;

	if(!errorTransitionCount && BATT_CE_READ)
	{
		if(BATT_STAT)
		{
			STAT_pin=1;
		}
		else
		{
			STAT_pin=0;
		}

		//Current_value=STAT_pin;

		if(STAT_pin!=Prev_value)
		{
			err_count++;
			Prev_value=STAT_pin;
		}
		else
		{
			err_count=0;
		//	Prev_value=STAT_pin;
		}
		errorTransitionCount=9;
	}

     if((err_count >= 5) && (!bat_err_flag) && home_flag)
     {
    	 bat_err_flag=true;
    	 err_count=0;
     }
  return bat_err_flag;
}

/****************************************************************************
* Function Name :
* Arguments     :
* Return type   :
* Description   :

*****************************************************************************/

void battery::updateStatus(void)
{

	//home_flag=1;

    temp_bat_ADC=ADC_read(BAT_SENSE_ADC);


	temp_bat_ADC=(temp_bat_ADC/10)*10;//20-07-2024

	battery_avg= (float) sampled.ADC_bat_status(temp_bat_ADC,150,5);//20-07-2024

	if(battery_avg < BATTERY_FULL-100)
	{
		full=false;
		if(!BT_mode)
		{
			BATT_CE_EN
		}
	}
	else if((battery_avg > BATTERY_FULL))
	{
		if( (!full)  )
		{
			 BATT_CE_DIS
			 full=true;
		}
	}

	if (battery_avg >= BATTERY_CRITICAL)
	{
	    perc_val = ( (battery_avg - BATTERY_CRITICAL) / range) * 100.0f;
	}
	else
	{
	    perc_val = 0;
	}

	percent=(uint16_t)smooth_percentage(perc_val);

	if(percent>99)
	{
		percent=99;
	}

	if(BATT_CE_READ)
	{
		showChargingAnimation(BLINK);
		if(!home_flag && !myBattery.self_test)
		{
			if(my_Menu.battery_per)
			{
				print_time(percent,2,0,0,11); // percent % in power off state
			}
			else
			{
				per_hours=((24*percent)/100);
				print_time(per_hours,2,0,0,11);
			}
		}
		else if((alarm.activeAlarm==AlarmType::NONE) && (alarm.activeError==ErrorType::NONE))
		{
			if(!my_Menu.menu_Flag && !service.service_Flag)
			{
			  //print_string(11,"  "); // clr percent in home screen

				if(my_Menu.battery_per)
				{
					print_time(percent,2,0,0,11); // percent % in power off state
				}
				else
				{
					per_hours=((24*percent)/100);
					print_time(per_hours,2,0,0,11);
				}
			}
		}

	}
	else
	{   if(home_flag)
		{
		   showBatteryLevel(percent);   //show BAT led level in stopstate

		   if(!my_Menu.menu_Flag && !service.service_Flag)
		   {
		     if(my_Menu.battery_per)
		   			{
		   				print_time(percent,2,0,0,11); // percent % in power off state
		   			}
		   			else
		   			{
		   				per_hours=((24*percent)/100);
		   				print_time(per_hours,2,0,0,11);
		   			}
		   }
		}
	    else
	    {
	    	//battery_level_disp(percent);
			B_LVL_1_RED_OFF();
			B_LVL_2_RED_OFF();
			B_LVL_3_RED_OFF();

			B_LVL_1_GREEN_OFF();
			B_LVL_2_GREEN_OFF();
			B_LVL_3_GREEN_OFF();
			B_LVL4_OFF();
			B_LVL5_OFF();
			BATTERY_OFF();
			if((alarm.activeAlarm==AlarmType::NONE) &&  (alarm.activeError==ErrorType::NONE))
			{
				print_string(11,"  "); //show BAT led OFF  in POWER OFF -NOT CHARGING
			}

	    }
	}

}

void battery::showBatteryLevel(uint8_t level)
{
    if (Prev_value == level) return;

    // Turn off all indicators
    auto turnOffAll = []()
						{
							B_LVL_1_RED_OFF(); B_LVL_2_RED_OFF(); B_LVL_3_RED_OFF();
							B_LVL_1_GREEN_OFF(); B_LVL_2_GREEN_OFF(); B_LVL_3_GREEN_OFF();
							B_LVL4_OFF(); B_LVL5_OFF();
						};
    turnOffAll();
    BATTERY_ON();

    // Turn on LEDs based on level
    if (level >= 80)
    {
        B_LVL_1_GREEN_ON(); B_LVL_2_GREEN_ON(); B_LVL_3_GREEN_ON();
        B_LVL4_ON(); B_LVL5_ON();
    }
	else if (level >= 60)
		{
			B_LVL_1_GREEN_ON(); B_LVL_2_GREEN_ON(); B_LVL_3_GREEN_ON();
			B_LVL4_ON();
		}
    else
		{
			B_LVL_1_RED_ON();

			if (level >= 20)
				{
				  B_LVL_2_RED_ON();
				}
			if (level >= 40)
				{
				  B_LVL_3_RED_ON();
				}
		}

    Prev_value = BLINK;
}


void battery::showChargingAnimation(uint8_t level)
{
    static uint8_t prev_level = 3;
    if (prev_level == level) return;

    // Turn off all indicators
    auto turnOffAll = []()
						{
							B_LVL_1_RED_OFF(); B_LVL_2_RED_OFF(); B_LVL_3_RED_OFF();
							B_LVL_1_GREEN_OFF(); B_LVL_2_GREEN_OFF(); B_LVL_3_GREEN_OFF();
							B_LVL4_OFF(); B_LVL5_OFF();
						};

    turnOffAll();
    BATTERY_ON();

    // Turn on LEDs progressively based on level
    if (level >= 1) B_LVL_1_GREEN_ON();
    if (level >= 2) B_LVL_2_GREEN_ON();
    if (level >= 3) B_LVL_3_GREEN_ON();
    if (level >= 4) B_LVL4_ON();
    if (level >= 5) B_LVL5_ON();

    prev_level = level;
}

uint16_t battery::smooth_percentage(float raw)
	 {
	 	filtered = (alpha * raw) + ((1.0f - alpha) * filtered);
	     return static_cast<uint16_t>(filtered);
	 }
