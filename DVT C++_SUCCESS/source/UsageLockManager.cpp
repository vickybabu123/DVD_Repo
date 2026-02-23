/*
 * UsageLockManager.cpp
 *
 *  Created on: 21-Aug-2025
 *      Author: Software4
 */
#include "UsageHoursLock.h"
#include "segment_header.h"
#include "Keypad.h"
#include "segment_header.h"
#include  "sound.h"
#include "Driver_Timer.h"
#include "I2C_Driver.h"
#include "power_functions.h"
#include "battery_24600.h"
//#include "driver_RTC.h"
#include "EXTERNAL_RTC.h"

#include <stdio.h>  // For printf simulation

UsageLockManager lockMgr;

extern uint8_t edit_blink;
extern uint16_t edit_blink_counter;

/*************************************************************************************
 * 1. Function : UsageLockManager::UsageLockManager()
 *
 * 2. Purpose  : Constructor to initialize the UsageLockManager object.
 *               Initializes usage hours, lock hours, password, and sets
 *               the initial application state.
 *
 * 3. Input    : None
 *
 * 4. Output   : None
 *************************************************************************************/
UsageLockManager::UsageLockManager()
    : useddays(0),
      usedHours(0),          // Initialize usedHours to 0
      lockHours(0),          // Initialize lockHours to 0
      password(1000),        // Default password set to 4499
      currentState(AppState::SHOW_USAGE) // Set initial state to SHOW_USAGE
{
}

bool UsageLockManager::is_locked()
{
    // Read lock configuration from EEPROM
    T_lockedays  = EEPROM_dataread(EEPROM_TOTAL_LOCKED_DAYS, 2);
    locked_day   = EEPROM_dataread(EEPROM_LOCKED_DAY, 1);
    locked_month = EEPROM_dataread(EEPROM_LOCKED_MONTH, 1);
    locked_year  = EEPROM_dataread(EEPROM_LOCKED_YEAR, 2);

    // Get current RTC time and convert to date-time
    now.getRTCDateTime(rtcDateTime);
    // Calculate days elapsed since lock date
    useddays = now.daysBetweenDates(locked_day, locked_month, locked_year,rtcDateTime);

    // If lock duration is 0 → unlimited (no lock)
    if (T_lockedays == 0) {
        return false;
    }

    // Locked when elapsed days >= allowed days
    return (useddays >= T_lockedays);
}


void UsageLockManager::showUsage_days()
{
    print_string(1, "rental");
    REMAIN_ON();

    T_lockedays = EEPROM_dataread(EEPROM_TOTAL_LOCKED_DAYS, 2);

    locked_day = EEPROM_dataread(EEPROM_LOCKED_DAY, 1);
    locked_month = EEPROM_dataread(EEPROM_LOCKED_MONTH,1);
    locked_year = EEPROM_dataread(EEPROM_LOCKED_YEAR, 2);

    //uint32_t current_time = RTC_GetTime();
	// Convert to date-time structure
	//unix_to_datetime_acc(current_time, &current_date);

    // Get current RTC date-time
        now.getRTCDateTime(rtcDateTime); // fill global rtcDateTime

   useddays = now.daysBetweenDates(locked_day, locked_month, locked_year,rtcDateTime);
    // Compute remaining days
    if (useddays >= T_lockedays)
    {
    	remaining_days = 0;   // expired
    }
     else
			{
    	      remaining_days = T_lockedays - useddays;
			}

    print_time(remaining_days, 4, 0, 0, 7);

}

void UsageLockManager::days_edit(uint16_t &days)
 {

	        REMAIN_OFF();
	        HOUR_OFF();
			print_string(1,"setday");

			/*print_time(hour,2, 0, 0, 7);
			print_time(mins,2, 0, 0, 9);*/

        	uint8_t loop=true;
        	uint8_t pos=0;

    		uint16_t temp_number=days;

        	uint8_t digit[4]={0,0,0,0};

        	print_time(temp_number,4, 0, 0, 7);

			digit[0] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[1] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[2] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[3] = temp_number % 10;     //

			temp_number=days;

        	while(loop)
        	{

				power_status();
				if(!device_on_flag)break;
				myBattery.updateStatus();

        		if(edit_blink)
    			   {
        			 print_string(7+(3-pos),"-");
    			   }
    			   else
    				{
    				   print_time(temp_number,4, 0, 0, 7);
    				}

        		switch (KEY.value)
        								{
        									//case 'u':
        									case VOL_UP_KEY: 	 // move cursor right

        										 if(pos<3)pos++;

        										 print_string(7+(3-pos),"-");
        										 beep(1);
        										 while(KEY.value);
        										 edit_blink_counter=0;
        										 print_time(temp_number,4, 0, 0, 7);
        										 break;

        									//case 'd':
        									case VOL_DOWN_KEY:    // move cursor left
        										if(pos)pos--;

        										//print_string(7+(3-pos),"-");
        										beep(1);
        										while(KEY.value);
        										edit_blink_counter=0;
        										print_time(temp_number,4, 0, 0, 7);
        										break;

        									case TIME_UP_KEY:     // increment digit

        									        if (digit[pos] < 9)
        									        {
        									        	 digit[pos]++;
        									        }
        									        else
        									        {
        									        	 digit[pos]=0;
        									        }
        									    temp_number = (digit[3] * 1000)+(digit[2] * 100)+(digit[1] * 10) + digit[0];

        									    beep(1);
        									    while (KEY.value);
        									    edit_blink_counter = 1001;
        									    break;

        									case TIME_DOWN_KEY:    // decrement digit

        									        if (digit[pos] > 0)
        									        {
        									        	digit[pos]--;
        									        }
        									        else
        									        {
        									        	digit[pos]=9;
        									        }

        									    temp_number = (digit[3] * 1000)+(digit[2] * 100)+(digit[1] * 10) + digit[0];

        									    beep(1);

        									    while (KEY.value);
        									    edit_blink_counter = 1001;
        									    break;


        									//case 'e':
        									/*case CLEAR_KEY:
        										currentState=AppState::SHOW_USAGE;
        										loop=0;
        										beep(5);
        										 while(KEY.value);
        										break;*/
        									//case 'q':
        									case MUTE_KEY:         // cancel
        										currentState=AppState::SHOW_USAGE;
        										loop=0;
        										beep(1);
        										while(KEY.value);
        										break;

        									case START_STOP_KEY:     // confirm
        									{
        										days = temp_number;

												//uint32_t current_time = RTC_GetTime();

												// Convert to date-time structure
												//unix_to_datetime_acc(current_time, &current_date);
        										 now.getRTCDateTime(rtcDateTime);

        										EEPROM_datawrite(EEPROM_TOTAL_LOCKED_DAYS,days, 2);

												EEPROM_datawrite(EEPROM_LOCKED_YEAR,rtcDateTime.year, 2);
												EEPROM_datawrite(EEPROM_LOCKED_DAY,rtcDateTime.day,1); //
												EEPROM_datawrite(EEPROM_LOCKED_MONTH,rtcDateTime.month,1); //
        										currentState=AppState::SHOW_USAGE;
        										//COLON_OFF();
        										print_string(7,"done");
        										beep(5);
        										delay_ms(500);



        										beep(1);
        										loop=0;
        									}
        									while(KEY.value);
        									break;
        								}
        	}
 }

/*************************************************************************************
 * 1. Function : void UsageLockManager::load_lock_used_hours(uint16_t current_used_minute)
 *
 * 2. Purpose  : Handles "lock used hours" logic. Updates accumulated usage time,
 *               converts minutes to hours, clamps values within limits,
 *               and saves the results back to EEPROM.
 *
 * 3. Input    : current_used_minute → Minutes of usage to be added
 *
 * 4. Output   : None
 *************************************************************************************/
void UsageLockManager::load_lock_used_hours(uint16_t current_used_minute)
{
    lockHours = EEPROM_dataread(EEPROM_total_hour_locked, 2);

    if (lockHours > 0)
    {
        already_saved_min = EEPROM_dataread(EEPROM_already_saved_min_lock, 1); // one time read update in boot rev_29_08_2025
        last_saved_hour   = EEPROM_dataread(EEPROM_last_saved_hour_lock, 2);

        already_saved_min += current_used_minute;     // Add new minutes
        last_saved_hour  += (already_saved_min / 60); // Convert full hours
        already_saved_min = (already_saved_min % 60); // Keep leftover minutes

        // Clamp: restrict values
        if (last_saved_hour >= lockHours)
        {
            last_saved_hour  = lockHours; // stop at lockHours
            already_saved_min = 0;        // reset minutes
        }
        else if (last_saved_hour > 9999)
        {
            last_saved_hour = 9999;       // hard cap
        }

        // Save back to EEPROM
        EEPROM_datawrite(EEPROM_last_saved_hour_lock, last_saved_hour, 2);
        EEPROM_datawrite(EEPROM_already_saved_min_lock, already_saved_min, 1);
    }
}

/*************************************************************************************
 * 1. Function : bool UsageLockManager::is_locked()
 *
 * 2. Purpose  : Checks if the device is locked based on usage hours.
 *               Reads the current used hours and lock hours from EEPROM
 *               and determines if the lock condition has been reached.
 *
 * 3. Input    : None
 *
 * 4. Output   : true  → Device is locked
 *               false → Device is not locked
 *************************************************************************************/
//bool UsageLockManager::is_locked()
//{
//    usedHours = EEPROM_dataread(EEPROM_last_saved_hour_lock, 2);
//    lockHours = EEPROM_dataread(EEPROM_total_hour_locked, 2);
//
//    // 0 → unlimited (no lock condition)
//    if (lockHours == 0)
//    {
//        return false;
//    }
//
//    // Locked when used hours >= lock hours
//    return (usedHours >= lockHours);
//}

/*************************************************************************************
 * 1. Function : void UsageLockManager::showUsage()
 *
 * 2. Purpose  : Displays remaining usage time on the device.
 *               Shows hours normally, but switches to minutes display
 *               when less than 1 hour remains.
 *
 * 3. Input    : None
 *
 * 4. Output   : None (updates display only)
 *************************************************************************************/
void UsageLockManager::showUsage()
{
    print_string(1, "rental");
    REMAIN_ON();

    lockHours = EEPROM_dataread(EEPROM_total_hour_locked, 2);   // one time read update in boot rev_29_08_2025
    usedHours = EEPROM_dataread(EEPROM_last_saved_hour_lock, 2);  // one time read update in boot

    // Compute remaining hours
    if (usedHours >= lockHours)
    {
        remaining_hrs = 0;   // expired
    } else
			{
				remaining_hrs = lockHours - usedHours;
			}

    if (remaining_hrs > 1 || remaining_hrs == 0) {
        // Normal case → show hours (including "0 HRS")
        HOUR_ON();						// common for print (time) rev_29_08_2025
        MIN_OFF();
        print_time(remaining_hrs, 4, 0, 0, 7);
    }
    else {
				// Last hour → check minutes
				already_saved_min = EEPROM_dataread(EEPROM_already_saved_min_lock, 1); // boundry rev_29_08_2025

				if (already_saved_min == 0) {
					// exactly 1 hr remaining → still show hours
					HOUR_ON();
					MIN_OFF();
					print_time(remaining_hrs, 4, 0, 0, 7);
				} else {
							mins = 60 - already_saved_min;
							MIN_ON();
							HOUR_OFF();
							print_time(mins, 4, 0, 0, 7);
						}
    		}
}


/*************************************************************************************
 * 1. Function : void UsageLockManager::passwordEdit()
 *
 * 2. Purpose  : Handles password entry and validation for editing usage hours.
 *               If the entered password is correct and the state is HOURS_EDIT,
 *               the user can modify the remaining hours (lockHours - usedHours).
 *
 * 3. Input    : None (password is collected via keypad)
 *
 * 4. Output   : None (may update lockHours or display failure message)
 *************************************************************************************/
void UsageLockManager::passwordEdit()
{
	e_password=0;
	password_edit(e_password);

    uint16_t enteredPassword = e_password; // collect from keys

    if(currentState == AppState::HOURS_EDIT)
    {
		if (verifyPassword(enteredPassword))
		{
			// Here we allow editing ONLY remaining hours (lockHours - usedHours)
			/*edittargetHours=0;
			if(lockHours>=usedHours)
				{
				   edittargetHours=lockHours-usedHours;
				}*/
			// User adjusts remaining hours
			days_edit(T_lockedays);
			// After edit, overwrite lockHours with the *new remaining hours*
			//lockHours = edittargetHours;

		}
		else
		{
			print_string(7,"fail");
			beep(2);delay_ms(80);beep(1);delay_ms(80);beep(2);
			currentState = AppState::SHOW_USAGE;
		}
    }
}
/*************************************************************************************
 * 1. Function : bool UsageLockManager::verifyPassword(uint16_t enteredPassword) const
 *
 * 2. Purpose  : Verifies if the entered password matches the stored password.
 *
 * 3. Input    : enteredPassword → Password provided by user
 *
 * 4. Output   : true  → Password is correct
 *               false → Password is incorrect
 *************************************************************************************/
bool UsageLockManager::verifyPassword(uint16_t enteredPassword) const
{
    return enteredPassword == password;
}

void UsageLockManager::load()
{
    // TODO: Replace with EEPROM read
}

void UsageLockManager::save()
{
    // TODO: Replace with EEPROM write
}

/*************************************************************************************
 * 1. Function : void UsageLockManager::password_edit(uint16_t &number)
 *
 * 2. Purpose  : Allows the user to enter/edit a 4-digit password via keypad.
 *               Supports navigation between digits, increment/decrement of
 *               digits, and confirmation/cancellation of the password entry.
 *
 * 3. Input    : number (reference) → variable where the entered password
 *                                   will be stored after editing
 *
 * 4. Output   : None (updates 'number' and modifies currentState accordingly)
 *************************************************************************************/
void UsageLockManager::password_edit(uint16_t &number)
        {
			MIN_OFF();
	        REMAIN_OFF();
	        HOUR_OFF();
	        print_string(1,"Entpas");

        	uint8_t loop=true;
        	uint8_t pos=3;

    		uint16_t temp_number=number;

        	uint8_t digit[4]={0,0,0,0};

        	print_time(temp_number,4, 0, 0, 7); // split fn rev_29_08_2025;

			digit[0] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[1] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[2] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[3] = temp_number % 10;     //

			temp_number=number;

        	while(loop)
        	{

				power_status();
				if(!device_on_flag)break;
				myBattery.updateStatus();

        		if(edit_blink)
    			   {
        			 print_string(7+(3-pos),"-");
    			   }
    			   else
    				{
    				   print_time(temp_number,4, 0, 0, 7);
    				}

        		switch (KEY.value)
        								{
        									//case 'u':
        									case VOL_UP_KEY:

        										 if(pos<3)pos++;

        										 print_string(7+(3-pos),"-");
        										 beep(1);
        										 while(KEY.value);
        										 edit_blink_counter=0;
        										 print_time(temp_number,4, 0, 0, 7);
        										 break;

        									//case 'd':
        									case VOL_DOWN_KEY:
        										if(pos)pos--;

        										//print_string(7+(3-pos),"-");
        										beep(1);
        										while(KEY.value);
        										edit_blink_counter=0;
        										print_time(temp_number,4, 0, 0, 7);
        										break;

        									case TIME_UP_KEY:

        									        if (digit[pos] < 9)
        									        {
        									        	 digit[pos]++;
        									        }
        									        else
        									        {
        									        	 digit[pos]=0;
        									        }
        									    temp_number = (digit[3] * 1000)+(digit[2] * 100)+(digit[1] * 10) + digit[0];

        									    beep(1);
        									    while (KEY.value);
        									    edit_blink_counter = 1001;
        									    break;

        									case TIME_DOWN_KEY:

        									        if (digit[pos] > 0)
        									        {
        									        	digit[pos]--;
        									        }
        									        else
        									        {
        									        	digit[pos]=9;
        									        }

        									    temp_number = (digit[3] * 1000)+(digit[2] * 100)+(digit[1] * 10) + digit[0];

        									    beep(1);

        									    while (KEY.value);
        									    edit_blink_counter = 1001;
        									    break;


        									//case 'e':
        									case CLEAR_KEY:
        										  beep(1);
        										  currentState = AppState::SHOW_USAGE;
        										  while(KEY.value);
        										  break;
        									//case 'q':
        									case MUTE_KEY:
        										loop=0;
        										currentState = AppState::SHOW_USAGE;
        										beep(1);
        										while(KEY.value);
        										break;

        									case START_STOP_KEY:
        									{
        										currentState = AppState::HOURS_EDIT;

        										number = temp_number;

        										//COLON_OFF();
        										print_string(7,"done");
        										beep(5);
        										delay_ms(500);



        										beep(1);
        										loop=0;
        									}
        									while(KEY.value);
        									break;
        								}
        	}
    }

/*************************************************************************************
 * 1. Function : void UsageLockManager::hour_edit(uint16_t &hour)
 *
 * 2. Purpose  : Allows the user to edit the lock hours via keypad input.
 *               Supports digit navigation, increment/decrement, cancel,
 *               and confirm actions. Updates EEPROM when confirmed.
 *
 * 3. Input    : hour (reference) → variable holding the current lock hours
 *                                    (updated with new value if confirmed)
 *
 * 4. Output   : None (modifies 'hour' and updates EEPROM on confirmation)
 *************************************************************************************/
void UsageLockManager::hour_edit(uint16_t &hour)
 {

	        REMAIN_OFF();
	        HOUR_ON();
			print_string(1,"sethrs");

			/*print_time(hour,2, 0, 0, 7);
			print_time(mins,2, 0, 0, 9);*/

        	uint8_t loop=true;
        	uint8_t pos=0;

    		uint16_t temp_number=hour;

        	uint8_t digit[4]={0,0,0,0};

        	print_time(temp_number,4, 0, 0, 7);

			digit[0] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[1] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[2] = temp_number % 10;     //
			temp_number = temp_number / 10;  //

			digit[3] = temp_number % 10;     //

			temp_number=hour;

        	while(loop)
        	{

				power_status();
				if(!device_on_flag)break;
				myBattery.updateStatus();

        		if(edit_blink)
    			   {
        			 print_string(7+(3-pos),"-");
    			   }
    			   else
    				{
    				   print_time(temp_number,4, 0, 0, 7);
    				}

        		switch (KEY.value)
        								{
        									//case 'u':
        									case VOL_UP_KEY: 	 // move cursor right

        										 if(pos<3)pos++;

        										 print_string(7+(3-pos),"-");
        										 beep(1);
        										 while(KEY.value);
        										 edit_blink_counter=0;
        										 print_time(temp_number,4, 0, 0, 7);
        										 break;

        									//case 'd':
        									case VOL_DOWN_KEY:    // move cursor left
        										if(pos)pos--;

        										//print_string(7+(3-pos),"-");
        										beep(1);
        										while(KEY.value);
        										edit_blink_counter=0;
        										print_time(temp_number,4, 0, 0, 7);
        										break;

        									case TIME_UP_KEY:     // increment digit

        									        if (digit[pos] < 9)
        									        {
        									        	 digit[pos]++;
        									        }
        									        else
        									        {
        									        	 digit[pos]=0;
        									        }
        									    temp_number = (digit[3] * 1000)+(digit[2] * 100)+(digit[1] * 10) + digit[0];

        									    beep(1);
        									    while (KEY.value);
        									    edit_blink_counter = 1001;
        									    break;

        									case TIME_DOWN_KEY:    // decrement digit

        									        if (digit[pos] > 0)
        									        {
        									        	digit[pos]--;
        									        }
        									        else
        									        {
        									        	digit[pos]=9;
        									        }

        									    temp_number = (digit[3] * 1000)+(digit[2] * 100)+(digit[1] * 10) + digit[0];

        									    beep(1);

        									    while (KEY.value);
        									    edit_blink_counter = 1001;
        									    break;


        									//case 'e':
        									/*case CLEAR_KEY:
        										currentState=AppState::SHOW_USAGE;
        										loop=0;
        										beep(5);
        										 while(KEY.value);
        										break;*/
        									//case 'q':
        									case MUTE_KEY:         // cancel
        										currentState=AppState::SHOW_USAGE;
        										loop=0;
        										beep(1);
        										while(KEY.value);
        										break;

        									case START_STOP_KEY:     // confirm
        									{
        										hour = temp_number;

												EEPROM_datawrite(EEPROM_total_hour_locked,hour, 2); // update new locked hour;
												EEPROM_datawrite(EEPROM_last_saved_hour_lock,0,2); // reset last used hour;
												EEPROM_datawrite(EEPROM_already_saved_min_lock,0,1); // reset last used min;
        										currentState=AppState::SHOW_USAGE;
        										//COLON_OFF();
        										print_string(7,"done");
        										beep(5);
        										delay_ms(500);



        										beep(1);
        										loop=0;
        									}
        									while(KEY.value);
        									break;
        								}
        	}
 }

