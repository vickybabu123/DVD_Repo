/*
 * Inflation.cpp
 *
 *  Created on: 06-May-2025
 *      Author: Software4
 */

#include "LPC55S16.h"
#include "Keypad.h"

#include "segment_header.h"
#include "Driver_ADC.h"
#include "STATE_LOOP.h"
#include "Driver_Timer.h"


#include "SPI.H"
#include "Inflation.h"
#include "WF100D_Pressure_Sensor.h"
#include "alarm_functions.h"
#include  "sound.h"
#include "power_functions.h"
#include "battery_24600.h"
#include "Service_Settings.h"
#include "menu_settings.h"
#include "UsageHoursLock.h"
#include "IO_EXPANDER_TCA9535.h"

#define ADC_REF     3.3f
#define ADC_MAX     4095.0f

#define R1 14000.0f
#define R2 5200.0f
#define DIVIDER_RATIO   (R2 / (R1 + R2))

void garment_detection(uint8_t inflation_counter);
void voltage_finding(uint8_t inflation_counter);
float adcToMotorVoltage(uint16_t adc_value);
void garment_detect_display();
void gradual_press_set(uint16_t target_pressure);

//uint8_t low_pressure_flag=0;
//uint8_t  is_target_reached=0;
//uint8_t v_prev_cycle;
//uint8_t v_current_cycle;
//uint8_t previous_voltage;
//uint8_t current_voltage;
//uint16_t temp_ADC;

uint8_t prev_selected_garm=6;
uint16_t det_dis_dly=0;

//uint8_t prev_cycle=0;
//uint8_t current_cycle=0;

//
extern uint8_t sol_arr[30];
extern uint8_t vol_lvl[6];
extern uint32_t LED_buff[50];
extern uint32_t LED_buff1[4];


extern uint32_t LED_ULN[50];

extern uint16_t disp_LSB[10];
extern uint16_t disp_MSB[10];

extern void DRV_8411_on();
extern void DRV_8411_off();





void theraphy_loop();








extern uint8_t vol;

extern uint8_t mute_time;

#define EXHAUST_PRESSURE         (80)      // Turn off at or above this

void elaps_time();
void remain_time();

TherapyRuntimeManager  Runtime;

void TherapyRuntimeManager::initializeTherapy()
{
  LOAD_SW_DISABLE();

  MOTOR_VOLTAGE_MIN();
  // MOTOR_VOLTAGE_MAX();
 // MOTOR_VOLTAGE_MED()
  CONFIG_TCA9535();

	prev_cycle=0;
	current_cycle=0;
	prev_selected_garm=5;
    loop = 1;
    inflation_counter = 0;
    rest_sec =0;
   // el_sec_counter = 0;
    therapy_flag=0;

    motor_is_on = false;
    DRV_8411_off();
    L_RGB_RED_OFF();
    R_RGB_RED_OFF();
    TARGET_OFF();
   // ELAPSED_ON();
    motor_on=0;
    live_pressure=0;
    right_gar_rejected=0;
    left_gar_rejected=0;

    edited_pressure=target_pressure;

    is_right_leg=my_Menu.sigle_mode;

	v_prev_cycle=0;
	previous_voltage=4;
	current_voltage=0;
	v_current_cycle=0;
	low_pressure_flag=0;
//	low_pressure_flag = true;
	is_target_reached=0;

    if(home.autoDetectEnabled)
    {
		if(my_Menu.sigle_mode)
		 {
			 if(is_right_leg==1) SINGLE_UNIFORM_RIGHT_GARM_INFLATE()
			 else if(is_right_leg==2)SINGLE_UNIFORM_LEFT_GARM_INFLATE()
		 }
		 else
		 {
			 UNIFORM_RIGHT_GARM_INFLATE();
		 }
		 solei_config();
			DRV_8411_on();
			therapy_neutralise=5;

			prev_selected_garm=0;
			target_pressure=60;
    }

    gradual_press_set(target_pressure);
}
void TherapyRuntimeManager::finalizeTherapy()
{
	loop = 0;
    print_string(1, " st"); print_string(4, "op ");

    beep(5);
    run_state = false;
    inflation_counter = 0;
    sol_arr[0] = sol_arr[1] = sol_arr[2] = 0;
    sol_arr[3] = sol_arr[4] = sol_arr[5] = 0;
    DRV_8411_off();
    solei_config();

    delay_ms(500);
    print_string(4, "   ");
    print_string(1, "   ");
    //el_sec_counter=5400;

    service.load_used_hours(el_sec_counter/60);
    lockMgr.load_lock_used_hours(el_sec_counter);

	UNIFORM_RIGHT_GARM_DEFLATE();
	UNIFORM_LEFT_GARM_DEFLATE();
	SINGLE_UNIFORM_RIGHT_GARM_DEFLATE();
	SINGLE_UNIFORM_LEFT_GARM_DEFLATE();
   // total_minutes=el_sec_counter/60;
}

void TherapyRuntimeManager::manageMotor(uint16_t pressure)
{
	 // --- Motor control with simple hysteresis ---
	    const uint16_t target = home.chamber[home.chamber_sel];
	    const uint16_t ON_THRESHOLD  = 20; // Motor ON below target-5
	    const uint16_t OFF_THRESHOLD = target + 5;                           // Motor OFF at target

	    if (motor_on)
	    {
	        if (!motor_is_on && pressure <= ON_THRESHOLD)
	        {
	            LOAD_SW_ENABLE();
	            CONFIG_TCA9535();
	            DRV_8411_on();
	            motor_is_on = true;
	        }
	        else if (motor_is_on && pressure >= OFF_THRESHOLD)
	        {
	            LOAD_SW_DISABLE();
	            CONFIG_TCA9535();
	            DRV_8411_off();
	            motor_is_on = false;

//	            // Mark chamber target reached
//	            is_target_reached = 1;
	        }
	    }
	    else
	    {
	        // Ensure motor OFF if therapy no longer requires it
	        if (motor_is_on)
	        {
	            LOAD_SW_DISABLE();
	            CONFIG_TCA9535();
	            DRV_8411_off();
	            motor_is_on = false;
	        }
	    }



    if ((!is_target_reached) &&
        ((inflation_counter >= 6 && inflation_counter <= 12) ||
		(inflation_counter >= 15 && inflation_counter <= 24)) &&
        (pressure >= home.chamber[home.chamber_sel])
		)
    {
        is_target_reached = 1;
    }

}

void TherapyRuntimeManager::exhaust_Solenoid(uint16_t pressure)
{
    if (live_pressure > EXHAUST_PRESSURE)
    {
        if (inflation_counter >= 0 && inflation_counter < 12)
        {
            sol_arr[0] = 0; solei_config(); delay_ms(1);
            sol_arr[0] = 1; solei_config(); delay_ms(1);
        }
        else if (inflation_counter >= 30 && inflation_counter < 42)
        {
            sol_arr[5] = 0; solei_config(); delay_ms(1);
            sol_arr[5] = 1; solei_config(); delay_ms(1);
        }
    }
}
void TherapyRuntimeManager::near_target_warning()
{
	if(device_on_flag)
	{
		if(Runtime.remaining_time<600)
		{
			ALM_NR_TAR_ON();
			 if(!warn_beep_count)
			 {
				 beep(2);
				 warn_beep_count=2;
			 }

		}
		else
		{
			ALM_NR_TAR_OFF();
		}
	}
}
void TherapyRuntimeManager::handleKeys()
{
    switch (KEY.value)
    {
        case MENU_KEY:
            beep(1); while (KEY.value); break;

        case START_STOP_KEY:
            finalizeTherapy(); while (KEY.value); break;

        case MUTE_KEY:
            live_pressure = 60;
            MUTE_ON();
            mute_time = 30;
            beep(1); while (KEY.value); break;

        case VOL_UP_KEY:
            if (G_sound_level < 4) G_sound_level++;
            KEY_VOL_ON(vol_lvl[G_sound_level]);
            beep(1); while (KEY.value);  KEY_VOL_OFF(vol_lvl[G_sound_level]); break;

        case VOL_DOWN_KEY:
            KEY_VOL_OFF(vol_lvl[G_sound_level]);
            if (G_sound_level) G_sound_level--;
            KEY_VOL_ON(vol_lvl[G_sound_level]);
            beep(1); while (KEY.value);  KEY_VOL_OFF(vol_lvl[G_sound_level]); break;

        case CLEAR_KEY:
            if (!lpress) lpress = 2000;
            if (lpress <= 50)
            {
            	/*home.TCF_pressure[0] = 0;
            	home.TCF_pressure[1] = 60;
            	home.TCF_pressure[2] = 65;
            	home.TCF_pressure[3] = 120;
                Runtime.target_time = 0;
                print_number(home.TCF_pressure[home.sel_GARM], 3, 0, 0, 4);
                beep(1); while (KEY.value);*/
            }
            break;
    }
}
void TherapyRuntimeManager::Tasks()
{
	initializeTherapy();
	while(loop)
	{
		power_status();
		if(!device_on_flag)break;

		// myBattery.updateStatus();


		disp_function();

		if(al_led_dly<4)
		{
			AL_GREEN_LED_OFF
			//L_RGB_GREEN_OFF();
		}
		else
		{
			AL_GREEN_LED_ON
			//L_RGB_GREEN_ON();
		}

		 live_pressure = read_smoothed_pressure();

         if(!blink_control)
         {
//        	 if(live_pressure < home.TCF_pressure[home.sel_GARM])
//        	 {
        		 print_number(live_pressure,3,0,0,1);
//        	 }
//        	 else
//				 {
//        		     print_number(home.TCF_pressure[home.sel_GARM],3,0,0,1);
//				 }

			  blink_control=0;
         }

         if (el_sec_counter >= (target_time * 60)
        		 || (el_sec_counter >=356400) )// 99 hours in sec
         {
                    finalizeTherapy();
                    break;

         }

         if(!therapy_neutralise)
         {
			if (therapy_flag)
				{
					therapy_flag  = false;  // Clear the flag
					//theraphy_loop();        // fun call every one seconds
					//if()
					if(my_Menu.sigle_mode)
					{
						single_mode_uniform_therapy_loop();
						//single_mode_sequen_therapy_loop();
					}
					else
					{
						normal_mode_uniform_therapy_loop();
						//normal_mode_sequen_therapy_loop();
					}
				   //sequen_therapy_loop();
				}
         }
         else if(therapy_neutralise>0 && therapy_neutralise<4)
         {
        	 DRV_8411_off();
        	 if(my_Menu.sigle_mode)
        	 {
        		 if(is_right_leg==1) SINGLE_UNIFORM_RIGHT_GARM_DEFLATE()
        		 else if(is_right_leg==2)SINGLE_UNIFORM_LEFT_GARM_DEFLATE()
        	 }
        	 else
        	 {
        		 UNIFORM_RIGHT_GARM_DEFLATE();
        	 }
        	 solei_config();
         }

		manageMotor(live_pressure);

		//garment_detection(inflation_counter);

		voltage_finding(inflation_counter);

		print_number((home.chamber[home.chamber_sel]),2,0,0,11);

		//Runtime.exhaust_Solenoid(live_pressure);

		 loop = alarm.checkConditions_uniform(live_pressure,inflation_counter);

		// loop = alarm.checkConditions_sequential(live_pressure,inflation_counter);


		near_target_warning();

		handleKeys();

	}

}

/*
🔁 Execution timeline (1 Hz tick)

Tick 0 → case 0 (Right Low)

Tick 4 → case 4 (Right Low+Mid)

Tick 8 → case 8 (Right Low+Mid+Upper)

Tick 12 → case 12 (Right deflate, Left Low)

Tick 16 → case 16 (Left Low+Mid)

Tick 20 → case 20 (Left Low+Mid+Upper)

Tick 24 → case 24 (Both deflate, Rest starts, rest_sec=36)

Then immediately inflation_counter reset → 0.

Tick 25–60 → Top check sees rest_sec > 0, just decrements and returns, ignoring inflation_counter.

Tick 61 → rest_sec == 0, so normal flow resumes. inflation_counter=0, so cycle restarts.
*/

// Sequential Therapy Loop (Single Leg - Configurable)
// Runs sequential inflation/deflation for either Right or Left leg
// Sequence: Right/Left (LOW → MID → UPPER) → Deflate → Rest
void TherapyRuntimeManager::single_mode_sequen_therapy_loop()
{
    // If still in rest period, just count down and return
    if (rest_sec)
    {
        rest_sec--;
        return;
    }

    // Therapy is active
    run_state = true;

    // Display current step number
    print_number(inflation_counter, 2, 0, 0, 4);

    // Sequential therapy stages
    switch (inflation_counter)
    {
        case 0:
            // Step 1: Inflate LOWER chamber
            DRV_8411_on();
            motor_on=true;
            if (is_right_leg==1)
            {
            	SINGLE_SEQ_RIGHT_GARM_LOW_INFLATE();
            }
            else
            {
            	SINGLE_SEQ_LEFT_GARM_LOW_INFLATE();
            }
            home.chamber_sel = 0;

			// Track cycle count
				current_cycle++;
				v_current_cycle = current_cycle;
				if (current_cycle > 50)
					{
					   current_cycle = 0;
					   v_current_cycle=0;
					}

			LOAD_SW_ENABLE();
			CONFIG_TCA9535();
			is_target_reached=0;
            break;

        case 4:
            // Step 2: Inflate LOWER + MIDDLE chambers
            DRV_8411_on();
            motor_on=true;
            if (is_right_leg==1)
            {
            	SINGLE_SEQ_RIGHT_GARM_LOW_MID_INFLATE();
            }
            else
            {
            	SINGLE_SEQ_LEFT_GARM_LOW_MID_INFLATE();
            }
            home.chamber_sel = 1;
            is_target_reached=0;
            break;

        case 8:
            // Step 3: Inflate LOWER + MIDDLE + UPPER chambers
            DRV_8411_on();
            motor_on=true;
            if (is_right_leg==1)
            {
            	SINGLE_SEQ_RIGHT_GARM_LOW_MID_UPPER_INFLATE();
            }
            else
            {
            	SINGLE_SEQ_LEFT_GARM_LOW_MID_UPPER_INFLATE();
            }
            home.chamber_sel = 2;
            is_target_reached=0;
            break;

        case 12:
            // Step 4: Release all chambers → complete cycle

            if (is_right_leg==1)
            {
            	SINGLE_SEQ_RIGHT_GARM_DEFLATE();
            } else
            {
            	SINGLE_SEQ_LEFT_GARM_DEFLATE();
            }
            home.chamber_sel = 0;

            // Motor OFF
            DRV_8411_off();
            motor_on=false;

            // Enter rest period before restarting cycle
            rest_sec = my_Menu.break_time[my_Menu.rest_time];

            LOAD_SW_DISABLE();
            CONFIG_TCA9535();

            break;

        default:
            // No action for other counts
            break;
    }

    // Increment cycle step
    inflation_counter++;

    // Reset after full sequence
    if (inflation_counter > 12)
    {
        inflation_counter = 0;
        DRV_8411_off();
    }

    // Update solenoid state
    solei_config();
}


// Normal Mode - Sequential Therapy Loop
// Alternates sequential inflation between RIGHT and LEFT garments
// Sequence: Right (LOW→MID→UPPER) → Deflate → Left (LOW→MID→UPPER) → Deflate → Rest
void TherapyRuntimeManager::normal_mode_sequen_therapy_loop()
{
    // If still in rest period, just count down and return
    if (rest_sec > 0)
    {
        rest_sec--;
        return;
    }

    // Therapy is running
    run_state = true;

    // Display cycle step (debug/monitoring)
    print_number(inflation_counter, 2, 0, 0, 4);

    switch (inflation_counter)
    {
        case 0: // Right - Lower
            DRV_8411_on();
            motor_on=true;
            SEQ_RIGHT_GARM_LOW_INFLATE();
            home.chamber_sel = 0;

			// Track cycle count
			current_cycle++;
			v_current_cycle = current_cycle;
			if (current_cycle > 50)
				{
				   current_cycle = 0;
				   v_current_cycle=0;
				}
			is_target_reached=0;
            LOAD_SW_ENABLE();
            CONFIG_TCA9535();
            break;

        case 4: // Right - Lower + Middle
            DRV_8411_on();
            motor_on=true;
            SEQ_RIGHT_GARM_LOW_MID_INFLATE();
            home.chamber_sel = 1;
            is_target_reached=0;
            break;

        case 8: // Right - Lower + Middle + Upper
            DRV_8411_on();
            motor_on=true;
            SEQ_RIGHT_GARM_LOW_MID_UPPER_INFLATE();
            home.chamber_sel = 2;
            is_target_reached=0;
            break;

        case 12: // Deflate Right, start Left - Lower
            SEQ_RIGHT_GARM_DEFLATE();

            DRV_8411_on();
            motor_on=true;
            SEQ_LEFT_GARM_LOW_INFLATE();
            home.chamber_sel = 0;
            break;

        case 16: // Left - Lower + Middle
            DRV_8411_on();
            motor_on=true;
            SEQ_LEFT_GARM_LOW_MID_INFLATE();
            home.chamber_sel = 1;
            is_target_reached=0;
            break;

        case 20: // Left - Lower + Middle + Upper
            DRV_8411_on();
            motor_on=true;
            SEQ_LEFT_GARM_LOW_MID_UPPER_INFLATE();
            home.chamber_sel = 2;
            is_target_reached=0;
            break;

        case 24: // End of sequence → Deflate both + Rest
            SEQ_LEFT_GARM_DEFLATE();
            SEQ_RIGHT_GARM_DEFLATE();
            home.chamber_sel = 0;

            DRV_8411_off();
            motor_on = false;

            // Apply rest period
            rest_sec = my_Menu.break_time[my_Menu.rest_time];

            LOAD_SW_DISABLE();
            CONFIG_TCA9535();

            break;

        default:
            // Nothing at other steps
            break;
    }

    // Step counter
    inflation_counter++;

    // Reset after full cycle
    if (inflation_counter > 24)
    {
        inflation_counter = 0;
        DRV_8411_off();
        motor_on = 0;
        motor_is_on = false;
    }

    // Update solenoid control
    solei_config();
}



// Normal Mode - Uniform Therapy Loop
// Alternates inflation between RIGHT and LEFT legs uniformly,
// then releases both and enters rest period.

/*   0-11 seconds: First garment inflation (12 seconds)

	12-23 seconds: Second garment inflation (12 seconds)

	24: Deflation and rest period
*/
void TherapyRuntimeManager::normal_mode_uniform_therapy_loop()
{
    // If device is in rest period → decrement and return
    if (rest_sec > 0)
    {
        rest_sec--;
        return;   // still in rest, nothing to do
    }

    // Therapy is running
    run_state = true;

    // Show current step count
    print_number(inflation_counter, 2, 0, 0, 4);

    switch (inflation_counter)
    {
        case 0: // Step 1: Inflate RIGHT side
            UNIFORM_LEFT_GARM_DEFLATE();    // Ensure LEFT side is released
            DRV_8411_on();                  // Motor ON
            motor_on=true;
            UNIFORM_RIGHT_GARM_INFLATE();   // Inflate RIGHT side uniformly

            is_target_reached = 0;          // Reset pressure target flag

            // Track cycle count
			current_cycle++;
			v_current_cycle = current_cycle;
			if (current_cycle > 50)
				{
				   current_cycle = 0;
				   v_current_cycle=0;
				}

            LOAD_SW_ENABLE();
            CONFIG_TCA9535();
            break;

        case 12: // Step 2: Inflate LEFT side
            UNIFORM_RIGHT_GARM_DEFLATE();   // Release RIGHT side
            DRV_8411_on();                  // Motor ON
            motor_on=true;
            UNIFORM_LEFT_GARM_INFLATE();    // Inflate LEFT side uniformly
            is_target_reached = 0;
            break;

        case 24: // Step 3: Rest Phase
            UNIFORM_RIGHT_GARM_DEFLATE();   // Release both sides
            UNIFORM_LEFT_GARM_DEFLATE();

            DRV_8411_off();                 // Motor OFF
            motor_on=false;
            // Load rest duration from menu settings
            rest_sec = my_Menu.break_time[my_Menu.rest_time];

            LOAD_SW_DISABLE();
            CONFIG_TCA9535();
            break;

        default:
            // Nothing to do at other steps
            break;
    }

    // Step counter
    inflation_counter++;

    // Reset loop after full cycle
    if (inflation_counter > 24)
    {
        inflation_counter = 0;
        DRV_8411_off();
        motor_on = 0;
        motor_is_on = false;
    }

    // Update solenoid configuration
    solei_config();
}


/*
   Single Mode - Uniform Therapy Loop
   Runs uniform inflation/deflation on only one selected leg (Right or Left)
*/

/*
 Steps 0-11: 12 seconds of inflation (each step = 1 second)
 Step 12: Start deflation and set 12-second rest period
*/
void TherapyRuntimeManager::single_mode_uniform_therapy_loop()
{
    // If still in rest phase → count down and return
    if (rest_sec > 0)
    {
        rest_sec--;
        return;
    }

    // Therapy active
    run_state = true;

    // Show step number
    print_number(inflation_counter, 2, 0, 0, 4);

    switch (inflation_counter)
    {
        case 0: // Inflate selected leg
        	is_target_reached = 0;          // Reset pressure target flag
            DRV_8411_on();
            motor_on=true;
            if (is_right_leg == 1)
            {
                // Inflate RIGHT leg uniformly
                SINGLE_UNIFORM_RIGHT_GARM_INFLATE();
            }
            else
            {
                // Inflate LEFT leg uniformly
                SINGLE_UNIFORM_LEFT_GARM_INFLATE();
            }

            // Update cycle counter (for tracking therapy progress)
			current_cycle++;
			v_current_cycle = current_cycle;
			if (current_cycle > 50)
			{
				current_cycle = 0;
				v_current_cycle=0;
			}

            LOAD_SW_ENABLE();
            CONFIG_TCA9535();
            break;

        case 12: // Deflate & Rest phase
            if (is_right_leg == 1)
            {
                SINGLE_UNIFORM_RIGHT_GARM_DEFLATE();
            }
            else
            {
                SINGLE_UNIFORM_LEFT_GARM_DEFLATE();
            }

            DRV_8411_off();
            motor_on = false;

            // Apply rest time before next cycle
            rest_sec = my_Menu.break_time[my_Menu.rest_time];

            LOAD_SW_DISABLE();
            CONFIG_TCA9535();
            break;

        default:
            // No action for other steps
            break;
    }

    // Step counter
    inflation_counter++;

    // Reset after one full inflate/deflate cycle
    if (inflation_counter > 12)
    {
        inflation_counter = 0;
        DRV_8411_off();
        motor_on = false;
        motor_is_on = false;
    }

    // Update solenoid config
    solei_config();
}





// Main display function — decides whether to show elapsed or remaining time
void TimeDisplay::disp_function()
{
    long calc_remaining = (long)(target_time * 60) - (long)el_sec_counter;  // Compute remaining

       if (calc_remaining < 0)                     // Prevent negative display
           calc_remaining = 0;

       remaining_time = calc_remaining;           // Store remaining time

    if (Runtime.remain_flag==1)
        {
    	    remain_time();
        }       // Show remaining time every 4th call
		else if(!Runtime.remain_flag)
		{
			elaps_time();
		}       // Otherwise show elapsed time


    if (com_blk)
    {
    	COLON_ON();
    	if (Runtime.remain_flag==2)remain_time();
    }                           // Enable blinking colon
    else
    {
    	COLON_OFF();
    	if (Runtime.remain_flag==2)elaps_time();
    }                           // Disable blinking colon

}

// Show elapsed time on display
void TimeDisplay::elaps_time()
{
	 REMAIN_OFF();                               // Turn off "remain" icon
	 ELAPSED_ON();
	 // Turn on "elapsed" icon
    if (el_sec_counter < 600)
    {                 // If less than 10 minutes
		HOUR_OFF();                             // Don't show hours
		MIN_OFF();
		HH_MIN_ON();                           // Hide hour label
		SECS_ON();
        TimeParts time(el_sec_counter);         // Break time into min/sec
        print_time(time.minutes, 2, 0, 0, 7);    // Print minutes

        print_time(time.seconds, 2, 0, 0, 9);    // Print seconds
                                  // Show second label
    }
    else
    {
		HH_MIN_OFF();
		SECS_OFF();                             // Hide seconds
		HOUR_ON();
		MIN_ON();
			// Hide seconds
        TimeParts time(el_sec_counter);
        print_time(time.hours, 2, 0, 0, 7);      // Print hours
        print_time(time.minutes, 2, 0, 0, 9);    // Print minutes
    }
}

// Show remaining time on display
void TimeDisplay::remain_time() {
    ELAPSED_OFF();                              // Turn off elapsed icon
    REMAIN_ON();                                // Turn on remain icon

//    long calc_remaining = (long)(target_time * 60) - (long)el_sec_counter;  // Compute remaining
//
//    if (calc_remaining < 0)                     // Prevent negative display
//        calc_remaining = 0;
//
//    remaining_time = calc_remaining;           // Store remaining time

    if (remaining_time < 600)
       {                 // If less than 10 minutes
    	HOUR_OFF();                             // Don't show hours
    	MIN_OFF();
    	HH_MIN_ON();                           // Hide hour label
    	SECS_ON();

           TimeParts time(remaining_time);         // Break time into min/sec
           print_time(time.minutes, 2, 0, 0, 7);    // Print minutes
                                    // Hide hour label
                                     // Show minute label
           print_time(time.seconds, 2, 0, 0, 9);    // Print seconds
                                 // Show second label
       }
       else
       {
    	   HH_MIN_OFF();
    	   SECS_OFF();                             // Hide seconds
    	   HOUR_ON();
    	   MIN_ON();
           TimeParts time(remaining_time);

           print_time(time.hours, 2, 0, 0, 7);      // Print hours
                                       // Show hour label
                                        // Hide minute label
           print_time(time.minutes, 2, 0, 0, 9);    // Print minutes
       }
}

void garment_detection(uint8_t inflation_counter)
{
	uint8_t targ_achived_sec=0;

	if(Runtime.run_state && home.autoDetectEnabled)
  {


		if(   (  (Runtime.live_pressure) >=  ( Runtime.target_pressure ) )
			  && ( 2 < inflation_counter && 12 > inflation_counter )
			  && (Runtime.prev_cycle!=Runtime.current_cycle)
			  && (Runtime.current_cycle<2)
		  )
		{
			Runtime.prev_cycle=Runtime.current_cycle;

			targ_achived_sec = inflation_counter;
			//print_number(targ_achived_sec,2,0,0,11);

			// Decide garment type

			    if (targ_achived_sec >= 8 && targ_achived_sec < 12)
			        home.sel_GARM = 1;   // thigh
			    else if ((targ_achived_sec >= 4 && targ_achived_sec <= 7))
			        home.sel_GARM = 2;   // calf
			    else
			        home.sel_GARM = 3;   // foot

			    if (Runtime.edited_pressure < home.TCF_MIN_limit[home.sel_GARM])
			    {
			        home.TCF_pressure[home.sel_GARM] = home.TCF_MIN_limit[home.sel_GARM];
			    }
			    else if ( Runtime.edited_pressure > home.TCF_MAX_limit[home.sel_GARM])
			    {
			        home.TCF_pressure[home.sel_GARM] = home.TCF_MAX_limit[home.sel_GARM];
			    }
			    else
			    {
			        home.TCF_pressure[home.sel_GARM] = Runtime.edited_pressure;
			    }

			    Runtime.target_pressure = home.TCF_pressure[home.sel_GARM];

			    gradual_press_set(Runtime.target_pressure);

			if(prev_selected_garm!=home.sel_GARM)
			{
				home.updateGarmentIndicators(home.sel_GARM);
				beep(5);
				prev_selected_garm=home.sel_GARM;
			}
		}

		 garment_detect_display();
    }
}

void gradual_press_set(uint16_t target_pressure)
{
	home.chamber_sel=0;//reset
	home.chamber[0]=  target_pressure; // 60
	home.chamber[1]= (target_pressure-5); //55
	home.chamber[2]= (target_pressure-10); //50
}

float adcToMotorVoltage(uint16_t adc_value)
{
    float v_adc = (adc_value / ADC_MAX) * ADC_REF;   // voltage at ADC pin
    float v_motor = v_adc / DIVIDER_RATIO;           // scale back to motor
    return v_motor;
}

void TherapyRuntimeManager::voltage_finding(uint8_t inflation_counter)
    {
        float voltage;

        bool can_update = (!is_target_reached)
                          && (v_prev_cycle != v_current_cycle)
                          && ((inflation_counter == 12 || inflation_counter == 24));

        if (!can_update) return;

        // Increment but clamp max at 2
        current_voltage = std::min<uint8_t>(current_voltage + 1, 2);

        // If voltage changed, update driver settings
        if (previous_voltage != current_voltage)
        {
            if (current_voltage == 1) MOTOR_VOLTAGE_MED()
            else if (current_voltage == 2) MOTOR_VOLTAGE_MAX()

            CONFIG_TCA9535();

            uint16_t temp_ADC = ADC_read(ADC_CH_PLUNGER_POT);
            voltage = adcToMotorVoltage(temp_ADC);

            if ((voltage < 7.0f) || (voltage > 10.0f))
            {
                voltage_error = 1;  // Voltage out of allowed range
            }
            else
            {
                voltage_error = 0;  // Voltage OK
            }

            previous_voltage = current_voltage;

           // beep(5);
            print_number(current_voltage, 2, 0, 0, 11);
        }
        else
        {
            // Voltage was already max, but still not reaching pressure
            low_pressure_flag = true;   // raise flag
            // alarm_beep();  // optional
        }

        v_prev_cycle = v_current_cycle;
    }


void garment_detect_display()
{
	static uint8_t mode=0;

	if((!home.sel_GARM) && (home.autoDetectEnabled))
	{
		if(!det_dis_dly)
		{
			if(mode==0)
			{
				home.updateGarmentIndicators(1);
				mode=1;
			}
			else if(mode==1)
				{
				   home.updateGarmentIndicators(2);
				   mode=2;
				}
			else if(mode==2)
				{
				  home.updateGarmentIndicators(3);
				  mode=0;
				}

			det_dis_dly=500;
		}

	}
}
