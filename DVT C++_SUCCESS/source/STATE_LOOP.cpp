/*
 * STATE_LOOP.cpp
 *
 *  Created on: 17-Apr-2025
 *      Author: Software4
 */
#include "LPC55S16.h"
#include "Keypad.h"

#include "segment_header.h"
#include "Driver_ADC.h"

#include "Driver_Timer.h"

#include "STATE_LOOP.h"
#include "Inflation.h"
#include "WF100D_Pressure_Sensor.h"
#include "vibration_sensor.h"
#include  "sound.h"
#include "alarm_functions.h"
#include "power_functions.h"
#include "battery_24600.h"
#include "menu_settings.h"
#include "Service_Settings.h"
#include "UsageHoursLock.h"
#include "IO_EXPANDER_TCA9535.h"

void akas_intro();


extern uint16_t device_on_flag;
extern uint16_t confirm_count;


//uint8_t run_stop;
extern uint8_t sol_arr[30];
extern uint8_t vol_lvl[6];
extern uint32_t LED_buff[50];
extern uint32_t LED_buff1[4];


extern uint32_t LED_ULN[50];

extern uint16_t disp_LSB[10];
extern uint16_t disp_MSB[10];

extern void DRV_8411_on();
extern void DRV_8411_off();

extern void solei_config(void);


void state_loop();


void off_design_screen();


//uint8_t vol=3;
uint8_t mute_time=0;


void off_full_screen();





extern void reset_variable();

homemanager home;  // Define the global object

homemanager::homemanager()
    : sel_GARM(0), loop(0), g_count(0)
{
    TCF_pressure[0] = 45;
    TCF_pressure[1] = 60;
    TCF_pressure[2] = 60;
    TCF_pressure[3] = 120;

    TCF_MAX_limit[0] = 65;
    TCF_MAX_limit[1] = 65;
    TCF_MAX_limit[2] = 65;
    TCF_MAX_limit[3] = 120;

    TCF_MIN_limit[0] = 30;
    TCF_MIN_limit[1] = 30;
    TCF_MIN_limit[2] = 30;
    TCF_MIN_limit[3] = 100;
}

void homemanager::home_settings()
{
	initialization();

		while(loop)
			{
			   power_status();

			   if(!device_on_flag)break;

			   myBattery.updateStatus();

			   show_display();

			   handlekeys();
			   alarm.al_err_stop_state();
			}

}

void homemanager::initialization()
{
	loop=true;
	myBattery.home_flag=true;
	ot_print=true;

	L_RGB_RED_OFF();
	R_RGB_RED_OFF();
	AL_GREEN_LED_OFF
	ALM_NR_TAR_OFF();
	myBattery.BLINK=0;

	alarm.stby_down=alarm.stby_time[alarm.stby_ctime];  // update stand by hours


	filtered=0.0;
	sol_arr[0] = 0;
	sol_arr[1] = 0;
	sol_arr[2] = 0;
	sol_arr[3] = 0;
	sol_arr[4] = 0;
	sol_arr[5] = 0;
	solei_config();


	show_garment();
	show_target();
	show_edited_pressure();

	MOTOR_VOLTAGE_MIN(); //7.6 v  2.058v adc // 7.40 1.999
	LOAD_SW_ENABLE();

	CONFIG_TCA9535();
	LPADC_Init(ADC_CH_PLUNGER_POT);
}

void homemanager::show_garment()
{
    switch (current_mode)
    {
        case PumpMode::Normal:
        case PumpMode::SingleGarment:
        {
            if (autoDetectEnabled)
            {
                // Normal mode / Single Garment + AutoDetect ON
                sel_GARM = 0;
            }
            updateGarmentIndicators(sel_GARM);
        }
        break;
    }
}


void homemanager::show_target()
{
	SECS_OFF();
	HH_MIN_OFF();
	ELAPSED_OFF();
	REMAIN_OFF();


	TARGET_ON();
	TIME_ON();
	HOUR_ON();
	COLON_ON();
	MIN_ON();

	TimeParts time(Runtime.target_time*60);

	print_time(time.hours,2,0,0,7);
	print_time(time.minutes,2,0,0,9);
}

void homemanager::show_edited_pressure()
{
	PRESSURE_ON();

	if (autoDetectEnabled)
	{
		// Normal mode + AutoDetect ON
		sel_GARM = 0;
		print_string(1,"detect");
	}
	else
	{
	    if(!sel_GARM)print_string(1," - ");
		else print_number(TCF_pressure[sel_GARM],3,0,0,1);
	}

}
void homemanager::updateGarmentIndicators(uint8_t sel_GARM)
{
    // First turn OFF all indicators
    FOOT_WHITE_OFF();
    CALF_WHITE_OFF();
    THIGH_WHITE_OFF();
    THIGH_RED_OFF();

    LEG_OUTLINE_ON();

    // Now turn ON depending on selected garment
    switch (sel_GARM)
    {
        case 1: // Thigh
            THIGH_WHITE_ON();
            CALF_WHITE_ON();
            break;

        case 2: // Calf
            CALF_WHITE_ON();
            break;

        case 3: // Foot
            FOOT_WHITE_ON();
            break;

        default:
            // Nothing selected → all OFF (already done)
            break;
    }
}

void homemanager::show_display()
{
    // Handle sound light mute
    if (!G_sound_light)
    {
        KEY_VOL_OFF(vol_lvl[G_sound_level]);
    }

    // Auto-detect garment display
    if (autoDetectEnabled)
    {
        if (ot_print)   // only print once
        {
            print_string(1, "detect");
            ot_print = false;
        }
        return; // nothing else to show when auto-detect is ON
    }

    // Manual garment display
    if (Runtime.com_blk)
    {
        // COLON_ON();

        if (!sel_GARM)
        {
            print_string(1, "---"); // indicate to select garment
        }
        else
        {
            print_number(TCF_pressure[sel_GARM], 3, 0, 0, 1); // selected garment edited pressure
        }
    }
    else
    {
        if (!sel_GARM)
        {
            print_string(1, "   "); // indicate to select garment
        }
    }
}


void homemanager::handlekeys()
{
	switch(KEY.value)
					{
					  case MENU_KEY:
					  {
						  beep(1);
						  alarm.goingto_standby_mode();
						  //calibrate_zero_psi();
						  my_Menu.func();

						  if(device_on_flag)
						  {
							  alarm.standby_mode_tohome();
							  beep(1);
						  }

					  }

					   while(KEY.value);
					  break;
					  case START_STOP_KEY:
					  {
					      // Always mute current volume level
					      KEY_VOL_OFF(vol_lvl[G_sound_level]);

					      // 🔒 Check rental/service lock
					      if (lockMgr.is_locked())
					      {
					          print_string(1, "Locked");
					          beep(5);
					          delay_ms(100);
					          beep(5);
					          delay_ms(100);
					          print_string(1, "      ");
					      }
					      // ▶️ Start conditions
					      else if ((Runtime.target_time && sel_GARM) ||
					               (autoDetectEnabled && Runtime.target_time))
					      {
					          loop = 0;   // exit loop → start therapy
					          print_string(1, "      ");
					          Runtime.target_pressure=TCF_pressure[sel_GARM]; // target pressure
					          beep(1);
					      }
					      // ❌ Invalid selection
					      else
					      {
					          // No garment selected AND auto-detect disabled
					          if (!sel_GARM && !autoDetectEnabled)
					          {
					              print_string(1, "SEL");
					              beep(5);
					              delay_ms(100);

					              print_string(4, "gar");
					              beep(5);

					              // Blink garment indicators one by one
					              for (uint8_t g_count = 0; g_count < 3; g_count++)
					              {
					                  if (g_count == 0) { THIGH_WHITE_ON(); CALF_WHITE_ON(); }
					                  if (g_count == 1) { CALF_WHITE_ON(); }
					                  if (g_count == 2) { FOOT_WHITE_ON(); }

					                  delay_ms(300);
					                  THIGH_WHITE_OFF();
					                  CALF_WHITE_OFF();
					                  FOOT_WHITE_OFF();
					              }

					              // Clear display
					              print_string(4, "   ");
					              print_string(1, "   ");
					          }
					          // ✔️ Garment selected → show target set
					          else
					          {
					              print_string(1, "SEt");
					              beep(5);
					              delay_ms(100);

					              print_string(1, "tar");
					              print_string(4, "get");
					              beep(5);
					              delay_ms(300);

					              // Clear "target"
					              print_string(4, "   ");
					              print_string(1, "   ");

					              // Show current target pressure
					              print_string(1, "      ");
					              print_number(TCF_pressure[sel_GARM], 3, 0, 0, 1);
					          }
					      }

					      // Wait for key release
					      while (KEY.value);
					  }
					  break;

					  case THIGH_KEY:
					  {
					      if (autoDetectEnabled)
					      {
					          // 🔄 Auto-detect active → manual selection not allowed
					          print_string(1, " auto ");
					          beep(5);
					          delay_ms(400);

					          print_string(1, "detect");
					          beep(5);
					      }
					      else
					      {
					          // Turn OFF other garment indicators
					          CALF_WHITE_OFF();
					          FOOT_WHITE_OFF();

					          // 👉 If thigh not selected → select it
					          if (sel_GARM != 1)
					          {
					              THIGH_RED_OFF();    // clear red if active
					              THIGH_WHITE_ON();   // light thigh indicator
					              CALF_WHITE_ON();    // show thigh+calf pairing (as per design)
					              sel_GARM = 1;

					              // Show current pressure for thigh garment
					              print_number(TCF_pressure[sel_GARM], 3, 0, 0, 1);
					          }
					          // 👉 If already selected → unselect
					          else
					          {
					              THIGH_WHITE_OFF();
					              print_string(1, "---");
					              sel_GARM = 0;
					          }

					          beep(1);

					          // Wait until key is released
					          while (KEY.value);
					      }
					  }

					  break;


					  case CALF_KEY:
					  {
					      if (autoDetectEnabled)
					      {
					          // 🔄 Auto-detect active → manual selection not allowed
					          print_string(1, " auto ");
					          beep(5);
					          delay_ms(400);

					          print_string(1, "detect");
					          beep(5);
					      }
					      else
					      {
					          // Turn OFF other garment indicators
					          THIGH_WHITE_OFF();
					          FOOT_WHITE_OFF();

					          // 👉 If calf not selected → select it
					          if (sel_GARM != 2)
					          {
					              CALF_WHITE_ON();
					              sel_GARM = 2;

					              // Show current pressure for calf garment
					              print_number(TCF_pressure[sel_GARM], 3, 0, 0, 1);
					          }
					          // 👉 If already selected → unselect
					          else
					          {
					              CALF_WHITE_OFF();
					              print_string(1, "---");
					              sel_GARM = 0;
					          }

					          beep(1);

					          // Wait until key is released
					          while (KEY.value);
					      }
					  }
					  break;

					  case FOOT_KEY:
					  {
					      if (autoDetectEnabled)
					      {
					          // 🔄 Auto-detect active → manual selection not allowed
					          print_string(1, " auto ");
					          beep(5);
					          delay_ms(400);

					          print_string(1, "detect");
					          beep(5);
					      }
					      else
					      {
					          // Turn OFF other garment indicators
					          THIGH_WHITE_OFF();
					          CALF_WHITE_OFF();

					          // 👉 If foot not selected → select it
					          if (sel_GARM != 3)
					          {
					              FOOT_WHITE_ON();
					              sel_GARM = 3;

					              // Show current pressure for foot garment
					              print_number(TCF_pressure[sel_GARM], 3, 0, 0, 1);
					          }
					          // 👉 If already selected → unselect
					          else
					          {
					              FOOT_WHITE_OFF();
					              sel_GARM = 0;
					              print_string(1, "---");
					          }

					          beep(1);

					          // Wait until key is released
					          while (KEY.value);
					      }
					  }
					  break;

					  case PRESS_UP_KEY:
					  {
					      if (sel_GARM || autoDetectEnabled)
					      {
					          // If within limit → increase pressure
					          if (TCF_pressure[sel_GARM] < TCF_MAX_limit[sel_GARM])
					          {
					              TCF_pressure[sel_GARM] += 5;
					              beep(1);
					          }
					          else
					          {
					              // Already at max limit → double-beep warning
					              beep(5);
					              delay_ms(100);
					              beep(5);
					              delay_ms(100);
					          }

					          // Always refresh the display with updated pressure
					          print_string(1, "      ");
					          print_number(TCF_pressure[sel_GARM], 3, 0, 0, 1);
					      }
					      else
					      {
					          // No garment selected → warning beeps
					          beep(5);
					          delay_ms(100);
					          beep(5);
					          delay_ms(100);
					      }

					      // Wait until key released, OR break on long press
					      while (KEY.value && (longpress < 300));
					  }
					  break;

					  case PRESS_DOWN_KEY:
					  {
					      if (sel_GARM || autoDetectEnabled)
					      {
					          if (TCF_pressure[sel_GARM] > TCF_MIN_limit[sel_GARM])
					          {
					              TCF_pressure[sel_GARM] -= 5;   // step down
					              beep(1);
					          }
					          else
					          {
					              // reached minimum → warning
					              beep(5);
					              delay_ms(100);
					              beep(5);
					              delay_ms(100);
					          }

					          // update display
					          print_string(1, "      ");
					          print_number(TCF_pressure[sel_GARM], 3, 0, 0, 1);
					      }
					      else
					      {
					          // no garment selected and not in auto mode
					          beep(5);
					          delay_ms(100);
					          beep(5);
					          delay_ms(100);
					      }

					      // wait until release or break if longpress exceeds threshold
					      while (KEY.value && (longpress < 300));
					  }
					  break;

					  case TIME_UP_KEY:
					  		  		  {
					  		  			TARGET_ON();
					  		  		    MIN_ON();
					  		  		    HOUR_ON();
					  		  		    if(Runtime.target_time<=(5940-5))
					  		  		    {
					  		  		      Runtime.target_time = Runtime.target_time+5;
					  		  		      beep(1);
					  		  		    }
					  		  		    else
					  		  		    {
					  		  		      Runtime.target_time=5940; // 99hr in  minutes
					  		  		      beep(5); delay_ms(100);beep(5);delay_ms(100);
					  		  		    }

					  		  		    TimeParts time(Runtime.target_time*60);

										print_time(time.hours,2,0,0,7);
										print_time(time.minutes,2,0,0,9);

					  		  		    //delay_ms(100);
					  		  		    while((KEY.value) && (longpress< 300));
					  		  		  }
					  		  		  break;
					  case TIME_DOWN_KEY:
					  		  		  {
					  		  			TARGET_ON();
										//ELAPSED_OFF();
										//COLON_ON();
					  		  			MIN_ON();
										HOUR_ON();
										if(Runtime.target_time>=5)
										{
											 Runtime.target_time = Runtime.target_time-5;
											beep(1);
										}
										else
										{
										  Runtime.target_time=0;
										  beep(5); delay_ms(100);beep(5);delay_ms(100);
										}
										TimeParts time(Runtime.target_time*60);
										print_time(time.hours,2,0,0,7);
										print_time(time.minutes,2,0,0,9);


										while((KEY.value) && (longpress< 300));
					  		  		  }
					  		  		  break;
										case MUTE_KEY:
										{
											beep(1);
											MUTE_ON();
											mute_count=30;
											while(KEY.value);
										}
										break;
					  case VOL_UP_KEY:
					  		  		  {

					  		  		   if(G_sound_level<4)
					  		  		   {
					  		  			G_sound_level++;
					  		  		   }
					  		  		    G_sound_light=5;
					  		  		    KEY_VOL_ON(vol_lvl[G_sound_level]);
										beep(1);
										while(KEY.value);

					  		  		  }
					  		  		 // KEY_VOL_OFF(vol_lvl[G_sound_level]);
					  		  		  break;
					  case VOL_DOWN_KEY:
									  {
										  KEY_VOL_OFF(vol_lvl[G_sound_level]);
										  if(G_sound_level)
										  {
											  G_sound_level--;
										  }
										  G_sound_light=5;
										  KEY_VOL_ON(vol_lvl[G_sound_level]);
											beep(1);
											while(KEY.value);

									  }
									  //KEY_VOL_OFF(vol_lvl[G_sound_level]);
									  break;
					  case CLEAR_KEY:
					                {
					                  Runtime.el_sec_counter=0;
						              TCF_pressure[0]=30;
						              TCF_pressure[1]=30;
						              TCF_pressure[2]=45;
						              TCF_pressure[3]=120;
						              print_number(TCF_pressure[sel_GARM],3,0,0,1);

						              Runtime.target_time=99*60;
						              TimeParts time(Runtime.target_time*60);
									  print_time(time.hours,2,0,0,7);
									  print_time(time.minutes,2,0,0,9);

						              beep(1);
						              while(KEY.value);
					                 }
									  break;

					  case MENU_CLEAR_KEY:
									  {
										  // start long press counter on first press
										  if (!longedpress)
										  {
											  longedpress = 2200;   // set initial countdown (2.2s for safety)
										  }

										  // check if still pressed and timer expired
										 // if (KEY.value && (longedpress < 200))   // ~2s elapsed
										  {
											  beep(1);
											  alarm.goingto_standby_mode();

											  service.run();   // enter service menu

											  if (device_on_flag)
											  {
												  alarm.standby_mode_tohome();
											  }

											  longedpress = 0;  // reset after action
										  }
									  }
									  break;



					}
}



void off_design_screen()
{
	int a=0;
              for(a=3;a<6;a++)
	 			{
	 				dispbuffer[a]=0x1;
	 				delay_ms(20);
	 				print_string(4,"   ");
	 			}


	 for(a=0;a<3;a++)
	 	{
	 		print_string(a," ");
	 		dispbuffer[a]=0x1;
	 		delay_ms(20);
	 	}
	 print_string(a," ");

		dispbuffer[2]=0x2;
		delay_ms(20);
		dispbuffer[2]=0x4;
		delay_ms(20);
		print_string(1,"   ");

	for(a=2;a>=0;a--)
		{

			dispbuffer[a]=0x8;
			delay_ms(20);
			print_string(1,"   ");
		}

	for(a=5;a>2;a--)
			{
				dispbuffer[a]=0x8;
				delay_ms(20);
				print_string(4,"   ");
			}


			dispbuffer[3]=0x10;
			delay_ms(20);
			dispbuffer[3]=0x20;
			delay_ms(20);
			print_string(4,"   ");

}


void power_off_screen()
{
	if(my_Menu.last_selected_sub_option[charge_mode])
	{
	FAST_CHARGE_ENABLE()
	}
	else
	{
	FAST_CHARGE_DISABLE()
	}
	CONFIG_TCA9535();
	SECS_OFF();
	MIN_OFF();
	COLON_OFF();
	TARGET_OFF();
	ELAPSED_OFF();
	PRESSURE_OFF();
	HOUR_OFF();
	HH_MIN_OFF();
	TIME_OFF();
	beep(1);

	print_string(1,"OFF");
	beep(2);beep(1);beep(1);
	delay_ms(200);

	print_string(4,"OFF");
	beep(2);beep(1);beep(1);
	delay_ms(200);

	print_string(7,"OFF");
	beep(2);beep(1);beep(1);

	for(int count=0;count<9;count++)
	{
		print_string(count+1," ");
		delay_ms(50);
	}


	print_string(1,"          ");
	Power_off_beep_sound();

}






