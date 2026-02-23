/*
 * alarm_functions.cpp
 *
 *  Created on: 17-May-2025
 *      Author: Software4
 */
#include "LPC55S16.h"
#include "alarm_functions.h"
#include "segment_header.h"
#include "driver_timer.h"

#include "Keypad.h"
#include "SPI.H"
#include "STATE_LOOP.h"
#include "vibration_sensor.h"
#include "Inflation.h"
#include  "sound.h"
#include "power_functions.h"
#include "battery_24600.h"
#include "WF100D_Pressure_Sensor.h"
#include "menu_settings.h"
#include "IO_EXPANDER_TCA9535.h"
#include "I2C_Driver.h"
#include "EXTERNAL_RTC.h"

extern void DRV_8411_off();
extern uint32_t LED_buff[50];
extern uint32_t LED_buff1[4];
extern uint32_t LED_ULN[50];

//extern uint8_t low_pressure_flag;
//extern uint8_t current_cycle;

//extern uint8_t alarm(uint8_t alarm);

AlarmErrorManager alarm;

uint8_t AlarmErrorManager::bootup()
{
	myBattery.self_test=true;
	now.rtc_error_flag=0;
	read_smoothed_pressure();
	EEPROM_datawrite(TEST_MEMORY,237,1);
	uint8_t eeprm_test = EEPROM_dataread(TEST_MEMORY,1);

	now.getRTCDateTime(rtcDateTime);

	 print_string(1, "          ");

	if (p_error_flag)
	    {
	        print_string(1, "pfa");
	        print_string(4, "Il");
	        triggerError(ErrorType::PRESSURE_SENSOR_FAILURE);
	        myBattery.self_test=false;
	        return 0;
	    }
		if(eeprm_test!=237)
		{
			triggerError(ErrorType::EEPROM_FAILURE);
			myBattery.self_test=false;
			 return 0;
		}

		if(now.rtc_error_flag)
		{
			triggerError(ErrorType::RTC_FAILURE);
			myBattery.self_test=false;
			 return 0;
		}
		return 1;
}

uint8_t AlarmErrorManager::checkConditions_uniform(uint16_t pressure, uint16_t inflation_counter )
{
    // Define meaningful constants
    constexpr uint8_t CRITICAL_BATTERY_LEVEL = 20;
//    constexpr uint16_t PRESSURE_SOLENOID_FAILURE_THRESHOLD = 60;
//    constexpr uint16_t PRESSURE_COMPRESSOR_FAILURE_THRESHOLD = 3;
//    constexpr uint16_t PRESSURE_NO_GARMENT_THRESHOLD = NO_GARMENT_PRESSURE;
//
//    constexpr uint16_t INFLATION_CYCLES_START = 0;
//    constexpr uint16_t SOLENOID_CHECK_INFLATION_1_CYCLES_END  = 1;
//    constexpr uint16_t SECOND_INFLATION_START = 12;
//    constexpr uint16_t SOLENOID_CHECK_INFLATION_2_CYCLES_END  = 13;
//    constexpr uint16_t PRESSURE_CHECK_CYCLE_1 = 2;
//    constexpr uint16_t PRESSURE_CHECK_CYCLE_2 = 14;
//    constexpr uint16_t END_CYCLE_1 = 11;
//    constexpr uint16_t END_CYCLE_2 = 23;

    static uint8_t HP_confm_flag=0;
    static uint8_t hp_prev_cycle=0;

    // Check conditions in order of priority
    if (myBattery.checkError())
    {
        alarm.triggerError(ErrorType::BATTERY_ERR);
        myBattery.bat_err_flag=false;
        // Don't clear flag here - handle it after error is resolved
        return 0;  // Alarm triggered
    }

    if ((myBattery.percent < CRITICAL_BATTERY_LEVEL) && (!btaldly))
    {
        triggerAlarm(AlarmType::BATTERY_LOW);
        return 0;
    }

    if (p_error_flag)
    {
        print_string(1, "pfa");
        print_string(4, "Il");
        triggerError(ErrorType::PRESSURE_SENSOR_FAILURE);
        return 0;
    }

    // Check if in inflation phase first 2 sec and pressure too high above 60 mmhg
    bool is_inflation_phase =
        (01 < inflation_counter  && inflation_counter  <= 2 ) ||
        (12 < inflation_counter  && inflation_counter  <= 13 );

    if (is_inflation_phase && pressure > 60)
    {
        print_time(pressure, 3, 0, 0, 4);
        print_string(1, "soL");
        triggerError(ErrorType::SOLENOID_FAILURE);
        return 0;
    }


    if (pressure >= 100) // over high pressure
            {
    	        print_time(pressure, 3, 0, 0, 1);
    	        print_string(4, "op");
				triggerAlarm(AlarmType::HIGH_PRESSURE);
				return 0;
            }

    // Check end-of-inflation_counter conditions
    bool is_end_cycle = (inflation_counter  == 11 || inflation_counter  == 23);

    if (is_end_cycle)
    {
	 // Check compressor failure
	  if( pressure < 2)
		{
			print_time(pressure, 3, 0, 0, 1);
			print_string(4, "air");
			triggerError(ErrorType::COMPRESSOR_FAILURE);
			return 0;
		}

        if (pressure < 10)
        {
            triggerAlarm(AlarmType::NO_GARMENT);
            return 0;
        }

        if ((pressure) >= (home.chamber[home.chamber_sel]+15)) // 45+15     >=60
        {
           if(Runtime.current_cycle != hp_prev_cycle)
           {
        	   HP_confm_flag++;

				if(HP_confm_flag>=2)
				{
					HP_confm_flag=0;
					print_time(pressure, 3, 0, 0, 1);
					print_time(home.chamber[home.chamber_sel]+15, 3, 0, 0, 4);
					triggerAlarm(AlarmType::HIGH_PRESSURE);
					return 0;
				}

				hp_prev_cycle = Runtime.current_cycle;
           }
        }
        else if(Runtime.current_cycle != hp_prev_cycle)
        {
        	HP_confm_flag=0;
        	hp_prev_cycle = Runtime.current_cycle;
        }

        if (
        		Runtime.low_pressure_flag &&
        		((pressure) <= (home.chamber[home.chamber_sel]-5))   // 45+5     <=40
		   )
        {
            print_time(pressure, 3, 0, 0, 1);
            print_time(home.chamber[home.chamber_sel]-5, 3, 0, 0, 4);
            triggerAlarm(AlarmType::LOW_PRESSURE);
            return 0;
        }
    }

    return 1;  // No alarm
}

uint8_t AlarmErrorManager::checkConditions_sequential(uint16_t pressure, uint16_t inflation_counter )
{
    constexpr uint8_t CRITICAL_BATTERY_LEVEL = 20;
    static uint8_t HP_confm_flag=0;
    static uint8_t hp_prev_cycle=0;

    // Check conditions in order of priority
    if (myBattery.checkError())
    {
        alarm.triggerError(ErrorType::BATTERY_ERR);
        myBattery.bat_err_flag=false;
        // Don't clear flag here - handle it after error is resolved
        return 0;  // Alarm triggered
    }

    if ((myBattery.percent < CRITICAL_BATTERY_LEVEL) && (!btaldly))
    {
        triggerAlarm(AlarmType::BATTERY_LOW);
        return 0;
    }

    if (p_error_flag)
    {
        print_string(1, "pfa");
        print_string(4, "Il");
        triggerError(ErrorType::PRESSURE_SENSOR_FAILURE);
        return 0;
    }

    // Check if in inflation phase first 2 sec and pressure too high above 60 mmhg
    bool is_inflation_phase =
        (01 <= inflation_counter  && inflation_counter  <= 1 ) ||
        (12 <= inflation_counter  && inflation_counter  <= 13 );

    if (is_inflation_phase && pressure > 100)
    {
        print_time(pressure, 3, 0, 0, 1);
        print_string(3, "soL");
        triggerError(ErrorType::SOLENOID_FAILURE);
        return 0;
    }

    // Check end-of-inflation_counter conditions
    bool is_end_cycle = (inflation_counter  == 11 || inflation_counter  == 23);

    if (is_end_cycle)
    {
	 // Check compressor failure
	  if( pressure < 2)
		{
			print_time(pressure, 3, 0, 0, 1);
			print_string(4, "air");
			triggerError(ErrorType::COMPRESSOR_FAILURE);
			return 0;
		}

        if (pressure < 10)
        {
            triggerAlarm(AlarmType::NO_GARMENT);
            return 0;
        }

        if ((pressure) >= (home.chamber[home.chamber_sel]+15)) // 45+15     >=60
        {
           if(Runtime.current_cycle != hp_prev_cycle)
           {
        	   HP_confm_flag++;

				if(HP_confm_flag>=2)
				{
					HP_confm_flag=0;
					print_time(pressure, 3, 0, 0, 1);
					print_time(home.chamber[home.chamber_sel]+15, 3, 0, 0, 4);
					triggerAlarm(AlarmType::HIGH_PRESSURE);
					return 0;
				}

				hp_prev_cycle = Runtime.current_cycle;
           }
        }
        else if(Runtime.current_cycle != hp_prev_cycle)
        {
        	HP_confm_flag=0;
        	hp_prev_cycle = Runtime.current_cycle;
        }
    }

    // Check end-of-inflation_counter conditions for low pressure
        is_end_cycle = (inflation_counter  == 12 || inflation_counter  == 24);

        if(is_end_cycle)
        {
			if (
				Runtime.low_pressure_flag &&
				!Runtime.is_target_reached   // 45+5     <=40
				)
			{
				print_time(pressure, 3, 0, 0, 1);
				print_time(home.chamber[home.chamber_sel], 3, 0, 0, 4);
				print_time(inflation_counter, 4, 0, 0, 7);
				while(!KEY.value);
				triggerAlarm(AlarmType::LOW_PRESSURE);

				return 0;
			}
        }

    return 1;  // No alarm
}

//uint8_t AlarmErrorManager::checkConditions_uniform(uint16_t pressure,uint16_t inflation_counter)
//{
//	uint8_t no_alarm=1;
//
//	//pressure=210;
////	pressure=5;
////	inflation_counter=5;
//	 if(myBattery.checkError())
//	   {
//		 alarm.triggerError(ErrorType::BATTERY_ERR);
//		 myBattery.bat_err_flag=false;
//		 no_alarm=0;
//	   }
//	 else if((myBattery.percent < 20) && (!btaldly))
//	{
//		triggerAlarm(AlarmType::BATTERY_LOW);
//		no_alarm=0;
//	}
//	else if(p_error_flag)
//	{
//		print_string(1,"pfa");
//		print_string(4,"Il");
//		triggerError(ErrorType::PRESSURE_SENSOR_FAILURE);
//		no_alarm=0;
//	}
//	else if((60<pressure) && ((0<=inflation_counter && inflation_counter<=1) || (12<=inflation_counter && inflation_counter<=21)) )
//	{
//		 print_time(pressure,3,0,0,4);
//		 print_string(1,"soL");//print_time(130,3,0,0,1);
//		triggerError(ErrorType::SOLENOID_FAILURE);
//		no_alarm=0;
//	}
//	else if(pressure< 3 && ((4<inflation_counter && inflation_counter<12) || (34<inflation_counter && inflation_counter<42)))
//	{
//		  print_time(pressure,3,0,0,1);
//		  print_string(4,"air");
//		  triggerError(ErrorType::COMPRESSOR_FAILURE);
//		  no_alarm=0;
//	}
//	 else if ((pressure< NO_GARMENT_PRESSURE) && (inflation_counter == 11 || inflation_counter == 23))
//	 		    {
//						triggerAlarm(AlarmType::NO_GARMENT);
//						no_alarm=0;
//	 		    }
///*	 else if(my_Menu.sigle_mode && !Runtime.right_gar_rejected && !Runtime.left_gar_rejected && (Runtime.el_sec_counter>24))
//	 		  {
//	 			 triggerAlarm(AlarmType::WRONG_GARMENT);
//	 			 no_alarm=0;
//	 		  }*/
//	else if (
//			   ( pressure >= MAX_PRESSURE ) && (inflation_counter == 11 || inflation_counter == 23)
//			)
//    {
//    	   print_time(pressure,3,0,0,1);
//    	   print_time(MAX_PRESSURE,3,0,0,4);
//
//    	  triggerAlarm(AlarmType::HIGH_PRESSURE);
//    	  no_alarm=0;
//    }
//   else if (
//				(low_pressure_flag && (pressure <= MIN_PRESSURE)) &&
//				(inflation_counter == 11 || inflation_counter == 23)
//		   )
//    {
//    	 print_time(pressure,3,0,0,1);
//    	 print_time(MIN_PRESSURE,3,0,0,4);
//    	 triggerAlarm(AlarmType::LOW_PRESSURE);
//    	 no_alarm=0;
//    }/*
//    else if (vibSensor.isVibrated())
//        	{
//        	  triggerAlarm(AlarmType::FALL_DETECTED);
//        	  no_alarm=0;
//        	  vibSensor.vibrated = false;
//        	}*/
//
//    /*else if (wrongGarmentDetected) got confusion in wrong garment & low pressure  // final the
//    {
//    	 triggerAlarm(AlarmType::WRONG_GARMENT);
//    }*/
//
//  /*  else if (pressure> 20 && (inflation_counter>4 && 12<inflation_counter))
//    {
//    	  triggerAlarm(AlarmType::NO_GARMENT);
//    	  no_alarm=0;
//    }*/
//
// /*   else if (batteryLevel < 20)
//    	{
//    	 triggerAlarm(AlarmType::BATTERY_LOW);
//    	}*/
//
//
// /*   else if (deviceIdleTime > 5 * 60)
//    	{
//    	  triggerAlarm(AlarmType::STANDBY_MODE);
//    	}*/
//
//
//  /*
//
//    else
//    	{
//    	 clearAlarm();
//    	}
//
//
//    // Error conditions
//    if (pressure> 5 && ((inflation_counter>4 && 12<inflation_counter) || (inflation_counter>4 && 12<inflation_counter)) )
//    	{
//    	   triggerError(ErrorType::COMPRESSOR_FAILURE);
//    	   no_alarm=0;
//    	}
//    else if (!solenoidWorking)  // when this alarm trigger we need to test by locking ad fill and release
//    	{
//    	  triggerError(ErrorType::SOLENOID_FAILURE);
//    	}*/
// /*   else if (!pressureSensorValid)
//        triggerError(ErrorType::PRESSURE_SENSOR_FAILURE);*/
// /*   else if (!batteryFunctional)
//    	{
//    	   triggerError(ErrorType::BATTERY_FAILURE);
//    	}*/
//
//
//  /*  else if (voltage < MIN_VOLTAGE)
//        triggerError(ErrorType::LOW_VOLTAGE);*/
//  /*  else
//        clearError();*/
//    return no_alarm;
//}
//uint8_t AlarmErrorManager::checkConditions_sequential(uint16_t pressure,uint16_t inflation_counter)
//{
//	uint8_t no_alarm=1;
//
//		//pressure=210;
//	//	pressure=5;
//	//	inflation_counter=5;
//	//BATT.percent=18;
//		/* if(myBattery.checkError())
//		   {
//			 alarm.triggerError(ErrorType::BATTERY_ERR);
//			 myBattery.bat_err_flag=false;
//			 no_alarm=0;
//		   }*/
//		  if((myBattery.percent < 20) && (!btaldly))
//		{
//			triggerAlarm(AlarmType::BATTERY_LOW);
//			no_alarm=0;
//		}
//	/*	else if(p_error_flag)
//		{
//			print_string(1,"pfa");
//			print_string(4,"Il");
//			triggerError(ErrorType::PRESSURE_SENSOR_FAILURE);
//			no_alarm=0;
//		}
//		else if((60<pressure) && ((0<=inflation_counter && inflation_counter<=1) || (30<=inflation_counter && inflation_counter<=31)) )
//		{
//			 print_time(pressure,3,0,0,4);
//			 print_string(1,"soL");//print_time(130,3,0,0,1);
//			triggerError(ErrorType::SOLENOID_FAILURE);
//			no_alarm=0;
//		}
//		else if(pressure< 3 && ((4<inflation_counter && inflation_counter<12) || (34<inflation_counter && inflation_counter<42)))
//		{
////			  print_time(pressure,3,0,0,1);
////			  print_string(4,"air");
//			  triggerError(ErrorType::COMPRESSOR_FAILURE);
//			  no_alarm=0;
//		}*/
//		  else if (pressure< NO_GARMENT_PRESSURE && ((10<=inflation_counter && inflation_counter<=11) || (22<=inflation_counter && inflation_counter<=23)))
//		  	 		    {
//		  	 //			      print_time(pressure,3,0,0,1);
//		  	 //			      print_time(10,3,0,0,4);
//
//		  /*		            if((Runtime.el_sec_counter<24) && (my_Menu.sigle_mode))
//		  		            {
//		  		            	if(!Runtime.right_gar_rejected && (10<=inflation_counter && inflation_counter<=11))
//		  		            	                    {
//		  		            		                   Runtime.right_gar_rejected=1;
//		  		            	                    }
//		  											else if((22<=inflation_counter && inflation_counter<=23))
//		  											{
//		  												   Runtime.left_gar_rejected=1;
//
//		  													if(Runtime.right_gar_rejected)
//		  													 {
//		  														triggerAlarm(AlarmType::NO_GARMENT);
//		  														no_alarm=0;
//		  													 }
//		  											}
//		  		            }
//		  		            else if (
//		  		            		  (  (!Runtime.right_gar_rejected) && (10<=inflation_counter && inflation_counter<=11)   ) ||
//		  							  (  (!Runtime.left_gar_rejected)  && (22<=inflation_counter && inflation_counter<=23)   )
//		  							)
//		  		            {
//
//		  						triggerAlarm(AlarmType::NO_GARMENT);
//		  						no_alarm=0;
//
//		  		            }*/
//
//		  	 		    }
//		  else if (
//		  				(low_pressure_flag && (pressure <= MIN_PRESSURE)) &&
//		  				(inflation_counter == 11 || inflation_counter == 23)
//		  			 )
//		      {
//		      	 print_time(pressure,3,0,0,1);
//		      	 print_time(MIN_PRESSURE,3,0,0,4);
//		      	 triggerAlarm(AlarmType::LOW_PRESSURE);
//		      	 no_alarm=0;
//		      }
//		/*else if ((pressure >= MAX_PRESSURE) && ((10<=inflation_counter && inflation_counter<12) || (40<=inflation_counter && inflation_counter<42)))
//	    {
//	    	   print_time(pressure,3,0,0,1);
//	    	   print_time(MAX_PRESSURE,3,0,0,4);
//
//	    	  triggerAlarm(AlarmType::HIGH_PRESSURE);
//	    	  no_alarm=0;
//	    }
//	    else if ((pressure <= MIN_PRESSURE) && ((10<=inflation_counter && inflation_counter<12) || (40<=inflation_counter && inflation_counter<42)) )
//	    {
//	    	 print_time(pressure,3,0,0,1);
//	    	 print_time(MIN_PRESSURE,3,0,0,4);
//	    	 triggerAlarm(AlarmType::LOW_PRESSURE);
//	    	 no_alarm=0;
//	    }
//	    else if (vibSensor.isVibrated())
//	        	{
//	        	  triggerAlarm(AlarmType::FALL_DETECTED);
//	        	  no_alarm=0;
//	        	  vibSensor.vibrated = false;
//	        	}*/
//
//    return no_alarm;
//}

uint8_t AlarmErrorManager::al_err_stop_state()
{
	uint8_t no_alarm=1;

	if(!stby_down)
				   {
					  if(stby_ctime!=0)
					  {
						   alarm.triggerAlarm(AlarmType::STANDBY_MODE);

						   stby_down=alarm.stby_time[stby_ctime];
						   no_alarm=0;
					  }
				   }
	else if(myBattery.checkError())
		   {
			 alarm.triggerError(ErrorType::BATTERY_ERR);
			 myBattery.bat_err_flag=false;
			 no_alarm=0;
		   }
	else if((myBattery.percent<20)  && (!btaldly))
	{
		 alarm.triggerAlarm(AlarmType::BATTERY_LOW);

		 no_alarm=0;
	}
	return no_alarm;
}

void AlarmErrorManager::triggerAlarm(AlarmType type)
{
	int loop=1;

    if (activeError != ErrorType::NONE) return; // Errors override alarms

    if (activeAlarm != type)
    {
        activeAlarm = type;

        applyAlarmBehavior(type);
        //tone_flag=0;
        while(loop)
        {
        	if (!isMuted())
        		{
        		   alarm_sound_tone();
        		}

			power_status();
			if(!device_on_flag)break;
			 myBattery.updateStatus();
			alarm_sound_tone();

			if(al_led_blink>=100)
			{
				 AL_RED_LED_OFF
			}
			else
			{
				AL_RED_LED_ON
			}

        	if(KEY.value==START_STOP_KEY)
        	{
//        		OFF_AlarmBehavior(type);
//        		activeAlarm = AlarmType::NONE;
        		print_string(1," st");
				print_string(4,"op ");
				beep(5);
				delay_ms(200);
				loop=0;
				print_string(4,"   ");
				print_string(1,"   ");
				beep(5);
				while(KEY.value);
				//break;
        	}
        	else if(KEY.value==MUTE_KEY)
				  {
					MUTE_ON();
					// 30 sec add this in handler
					mute_count=30;
					//beep(1);
				  }

        }
        OFF_AlarmBehavior(type);
        activeAlarm = AlarmType::NONE;

    }
}

void AlarmErrorManager::triggerError(ErrorType type)
{
	int loop=1;

    if (activeError != type)
    {
        activeError = type;
        applyErrorBehavior(type);
       // tone_flag=0;
       // while(1);
             while(loop)
             {
            	  power_status();
            	  if(!device_on_flag)break;

            	  myBattery.updateStatus();

            	 alarm_sound_tone();


            	 if(al_led_blink>=100)
            	 		{
            		         AL_RED_LED_OFF
            	 		}
            	 		else
            	 		{
            	 			AL_RED_LED_ON
            	 		}

             	if(KEY.value==START_STOP_KEY)
             	{
             		//OFF_ErrorBehavior(type);
             		//activeError = ErrorType::NONE;
             		print_string(1," st");
     				print_string(4,"op ");
     				beep(5);
     				delay_ms(200);
     				loop=0;
     				print_string(4,"   ");
     				print_string(1,"   ");
     				beep(5);
     				while(KEY.value);
     				//break;
             	}
             	else if(KEY.value==MUTE_KEY)
					  {
						MUTE_ON();
						// 30 sec add this in handler
						mute_count=30;
						//beep(1);
					  }
             }
             OFF_ErrorBehavior(type);
             activeError = ErrorType::NONE;

    }
}

void AlarmErrorManager::applyAlarmBehavior(AlarmType type)
{


    // AlarmLED_Red_On();
	//ERROR_OFF();
	ALARM_ON();
	AL_GREEN_LED_OFF

	L_RGB_BLUE_OFF()
	R_RGB_BLUE_OFF()
	L_RGB_GREEN_OFF()
	R_RGB_GREEN_OFF()
	//while(1);
	print_string(11,"  ");
	ALM_NR_TAR_OFF();
    switch (type)
    {
        case AlarmType::HIGH_PRESSURE:  {
										 HI_PRES_ON();
											if(home.sel_GARM==1)
												  {
													THIGH_WHITE_OFF(); CALF_WHITE_OFF();
													THIGH_RED_ON(); CALF_RED_ON();
												  }
											  else if(home.sel_GARM==2)
												  {
												    CALF_WHITE_OFF(); CALF_RED_ON();
												  }
											  else if(home.sel_GARM==3)
											  {
												  FOOT_WHITE_OFF(); FOOT_RED_ON();
											  }

											if(Runtime.is_right_leg==1)R_RGB_RED_ON()
											else if(Runtime.is_right_leg==2)L_RGB_RED_ON()
											else if (Runtime.inflation_counter>11)  L_RGB_RED_ON()
											else  R_RGB_RED_ON()
										 }
 	 	 	 	                         break;
        case AlarmType::LOW_PRESSURE:
									{
									  LO_PRES_ON();
										if(home.sel_GARM==1)
										  {
											 THIGH_WHITE_OFF(); CALF_WHITE_OFF();
											 THIGH_RED_ON(); CALF_RED_ON();
										  }
										else if(home.sel_GARM==2)
										  {
											 CALF_WHITE_OFF();CALF_RED_ON();
										  }
										else if(home.sel_GARM==3)
										{
											FOOT_WHITE_OFF(); FOOT_RED_ON();
										}

										if(Runtime.is_right_leg==1)R_RGB_RED_ON()
										else if(Runtime.is_right_leg==2)L_RGB_RED_ON()
										else if (Runtime.inflation_counter>11)  L_RGB_RED_ON()
										else  R_RGB_RED_ON()
									}
									break;

        case AlarmType::WRONG_GARMENT:
        	                          {
        	                        	   WRNG_GAR_ON();
        	                        	   if(home.sel_GARM==1)
											  {
												 THIGH_WHITE_OFF(); CALF_WHITE_OFF();
												 THIGH_RED_ON(); CALF_RED_ON();
											  }
											else if(home.sel_GARM==2)
											  {
												 CALF_WHITE_OFF();CALF_RED_ON();
											  }
											else if(home.sel_GARM==3)
											{
												FOOT_WHITE_OFF(); FOOT_RED_ON();
											}

											if(Runtime.is_right_leg==1)R_RGB_RED_ON()
											else if(Runtime.is_right_leg==2)L_RGB_RED_ON()
											else if (Runtime.inflation_counter>11)  L_RGB_RED_ON()
											else  R_RGB_RED_ON()
        	                        	   L_RGB_RED_ON();
        	                          }
        	                          break;
        case AlarmType::NO_GARMENT:
									{
									  NO_GAR_ON();
									  if(home.sel_GARM==1)
										  {
											THIGH_WHITE_OFF(); CALF_WHITE_OFF();
											THIGH_RED_ON(); CALF_RED_ON();
										  }
										else if(home.sel_GARM==2)
										  {
											 CALF_WHITE_OFF(); CALF_RED_ON();
										  }
										else if(home.sel_GARM==3)
										{
											FOOT_WHITE_OFF(); FOOT_RED_ON();
										}

										if(Runtime.is_right_leg==1)R_RGB_RED_ON()
										else if(Runtime.is_right_leg==2)L_RGB_RED_ON()
										else if (Runtime.inflation_counter>11)  L_RGB_RED_ON()
										else  R_RGB_RED_ON()

									  break;
									}
        //case AlarmType::NEAR_TARGET:     ShowSymbol("NEAR_TARGET");    Buzzer_SingleBeep(); break;
        case AlarmType::BATTERY_LOW:     BATT_LOW_ON();  break;
        case AlarmType::STANDBY_MODE:
									{
										goingto_standby_mode();
										//ERROR_OFF();
										//ALARM_ON();
										STANDBY_ON();

										//battery_status();
										break;
									}
        case AlarmType::FALL_DETECTED:   FALL_DET_ON();  break;

        default: break;
    }
    PauseTherapy();
}
void AlarmErrorManager::OFF_AlarmBehavior(AlarmType type)
{
    // Turn off alarm indicators instead of turning them on
    // Commenting out the buzzer and LED activation
    // if (!isMuted()) beep(1); // Buzzer_On();
    // AlarmLED_Red_On();
	ALARM_OFF();
	AL_RED_LED_OFF

	if(Runtime.is_right_leg==1)R_RGB_RED_OFF()
	else if(Runtime.is_right_leg==2)L_RGB_RED_OFF()
	else if (Runtime.inflation_counter>11)  L_RGB_RED_OFF()
	else  R_RGB_RED_OFF()

    switch (type)
    {
        case AlarmType::HIGH_PRESSURE:
                                         {
        	 	 	 	 	 	 	 	 	HI_PRES_OFF();
											if(home.sel_GARM==1)
												  {
													  THIGH_RED_OFF();CALF_RED_OFF();
												  }
											  else if(home.sel_GARM==2)
												  {
													  CALF_RED_OFF();
												  }
											  else if(home.sel_GARM==3)
											  {
												  FOOT_RED_OFF();
											  }
        								 }
        	 	 	 	 	 	 	 	 	 break;

        case AlarmType::LOW_PRESSURE:
        								{
        	                              LO_PRES_OFF();
        	                              if(home.sel_GARM==1)
        	                            	  {
        	                            	  	  THIGH_RED_OFF();CALF_RED_OFF();
        	                            	  }
        	                              else if(home.sel_GARM==2)
        	                            	  {
        	                            	  	  CALF_RED_OFF();
        	                            	  }
        	                              else if(home.sel_GARM==3)
        	                              {
        	                            	  FOOT_RED_OFF();
        	                              }

										}
        								break;
        case AlarmType::WRONG_GARMENT:   WRNG_GAR_OFF();

                                         break;
        case AlarmType::NO_GARMENT:
									{
										NO_GAR_OFF();
										if(home.sel_GARM==1)
											  {
												  THIGH_RED_OFF();
											  }
										  else if(home.sel_GARM==2)
											  {
												  CALF_RED_OFF();
											  }
										  else if(home.sel_GARM==3)
										  {
											  FOOT_RED_OFF();
										  }

										break;

									}
        // case AlarmType::NEAR_TARGET:  HideSymbol("NEAR_TARGET"); break;
        case AlarmType::BATTERY_LOW:     BATT_LOW_OFF(); btaldly=10; break;
        case AlarmType::STANDBY_MODE:
									{
										STANDBY_OFF();
												if(device_on_flag)
												{
													standby_mode_tohome();
												}
									}
        case AlarmType::FALL_DETECTED:   FALL_DET_OFF();  break;

        default: break;
    }

}
void AlarmErrorManager::applyErrorBehavior(ErrorType type)
{
    //Buzzer_On();
    ERROR_ON();
    AL_GREEN_LED_OFF
	L_RGB_BLUE_OFF()
	R_RGB_BLUE_OFF()
	L_RGB_GREEN_OFF()
	R_RGB_GREEN_OFF()
	ALM_NR_TAR_OFF();
    switch (type)
    {
        case ErrorType::COMPRESSOR_FAILURE:      print_string(11,"01"); break;
        case ErrorType::SOLENOID_FAILURE:        print_string(11,"02"); break;
        case ErrorType::PRESSURE_SENSOR_FAILURE: print_string(11,"03"); break;
        case ErrorType::BATTERY_FAILURE:         print_string(11,"04");break;
        case ErrorType::LOW_VOLTAGE:             print_string(11,"05"); break;
        case ErrorType::BATTERY_ERR:
        	                 	 	 { print_string(11,"06");
										B_LVL_1_RED_OFF();
										B_LVL_2_RED_OFF();
										B_LVL_3_RED_OFF();
										B_LVL_1_GREEN_OFF();
										B_LVL_2_GREEN_OFF();
										B_LVL_3_GREEN_OFF();
										B_LVL4_OFF();
										B_LVL5_OFF();
										break;
									  }
        case ErrorType::EEPROM_FAILURE: print_string(11,"07");  break;
        case ErrorType::RTC_FAILURE:    print_string(11,"08");  break;
        default: break;
    }
    PauseTherapy();
   // HaltOperation();
}
void AlarmErrorManager::OFF_ErrorBehavior(ErrorType type)
{
    //Buzzer_On();
    ERROR_OFF();
    print_string(11,"  ");
    AL_RED_LED_OFF
    switch (type)
    {
        case ErrorType::COMPRESSOR_FAILURE:           break;
        case ErrorType::SOLENOID_FAILURE:             break;
        case ErrorType::PRESSURE_SENSOR_FAILURE:      break;
        case ErrorType::BATTERY_FAILURE:              break;
        case ErrorType::LOW_VOLTAGE:                  break;
        case ErrorType::BATTERY_ERR:   btaldly=10;    break;
        case ErrorType::EEPROM_FAILURE:               break;
        case ErrorType::RTC_FAILURE:                  break;
        default: break;
    }

   // HaltOperation();
}
void AlarmErrorManager::clearAlarm()
{
    activeAlarm = AlarmType::NONE;
}

void AlarmErrorManager::clearError()
{
    activeError = ErrorType::NONE;
}

void AlarmErrorManager::muteBuzzer()
{
	muteTimestamp=30;
}

bool AlarmErrorManager::isMuted() const
{
    return muteTimestamp; // 30s mute
}

AlarmType AlarmErrorManager::getActiveAlarm() const
{
    return activeAlarm;
}

ErrorType AlarmErrorManager::getActiveError() const
{
    return activeError;
}

void AlarmErrorManager::reset()
{
    clearAlarm();
    clearError();
}
void AlarmErrorManager::PauseTherapy()
{
	sol_arr[0]=0; sol_arr[1]=0; sol_arr[2]=0;
	sol_arr[3]=0; sol_arr[4]=0; sol_arr[5]=0;
	DRV_8411_off();
	solei_config();
	R_RGB_GREEN_OFF();
	L_RGB_GREEN_OFF();
}

void AlarmErrorManager::goingto_standby_mode()
{
	MIN_OFF();
	CALF_WHITE_OFF();
	FOOT_WHITE_OFF();
	THIGH_WHITE_OFF();
//	LEG_OUTLINE1_OFF();
//	LEG_OUTLINE2_OFF();
	ALL_KEYPAD_LED_OFF();
	LEG_OUTLINE_OFF();

	 delay_ms(400);
	 print_string(1,"   ");
	 print_string(4,"   ");
	 PRESSURE_OFF();


	delay_ms(400);
	HOUR_OFF();
	HH_MIN_OFF();
	TIME_OFF();
	KEY_VOL_OFF(vol_lvl[G_sound_level]);

	SECS_OFF();
	MIN_OFF();
	 COLON_OFF();
	TARGET_OFF();
	print_string(7,"  ");
	print_string(9,"  ");
	delay_ms(400);
	//BATTERY_OFF();

}

void AlarmErrorManager::standby_mode_tohome()
{
	STANDBY_OFF();
	MIN_OFF();
	SLASH_OFF();
	HH_MIN_OFF();
	SYS_OFF();
	DIA_OFF();

	ALL_KEYPAD_LED_ON();
	LEG_OUTLINE_ON();

	print_string(1,"            ");
//	LEG_OUTLINE1_ON();
//					LEG_OUTLINE2_ON();

home.sel_GARM=my_Menu.last_selected_sub_option[default_garment];
my_Menu.battery_per=my_Menu.last_selected_sub_option[battery_Indication];
Runtime.remain_flag=my_Menu.last_selected_sub_option[default_time_display];
Runtime.target_time=my_Menu.last_selected_sub_option[default_target_time];
my_Menu.rest_time=my_Menu.last_selected_sub_option[interval_time];

my_Menu.sigle_mode  = my_Menu.last_selected_sub_option[single_garm_mode];

alarm.stby_ctime=my_Menu.last_selected_sub_option[standby_mode];
stby_down=alarm.stby_time[stby_ctime];

home.autoDetectEnabled = my_Menu.last_selected_sub_option[SMART_MODE];
if(home.autoDetectEnabled)home.sel_GARM=0;


                home.updateGarmentIndicators(home.sel_GARM);

	            delay_ms(200);

	            if(home.sel_GARM)print_number(home.TCF_pressure[home.sel_GARM],3,0,0,1);
	          	PRESSURE_ON();
	          	delay_ms(200);

			    TimeParts time(Runtime.target_time*60);
			    print_time(time.hours,2,0,0,7);
			    print_time(time.minutes,2,0,0,9);
				HOUR_ON();
				MIN_ON();
				//HH_MIN_ON();
				TIME_ON();
				//BATTERY_ON();
				//KEY_VOL_ON(vol_lvl[G_sound_level]);

				SECS_OFF();


				REMAIN_OFF();
				ELAPSED_OFF();
				TARGET_ON();
				MIN_ON();
				COLON_ON();

}
