/*
 * Bootup.cpp
 *
 *  Created on: 15-Jul-2025
 *      Author: Software4
 */
#include "Bootup.h"
#include "menu_settings.h"
#include "Inflation.h"
#include "alarm_functions.h"
#include "STATE_LOOP.h"
#include "I2C_Driver.h"
//#include "driver_RTC.h"
#include "EXTERNAL_RTC.h"
#include "WF100D_Pressure_Sensor.h"
#include "IO_EXPANDER_TCA9535.h"

void boot_up();
extern uint16_t store_val;

void default_values_update();

void boot_up()
{
	my_Menu.loadFromEEPROM();

	home.sel_GARM=my_Menu.last_selected_sub_option[default_garment];
	my_Menu.battery_per=my_Menu.last_selected_sub_option[battery_Indication];
	Runtime.remain_flag=my_Menu.last_selected_sub_option[default_time_display];
	Runtime.target_time=my_Menu.last_selected_sub_option[default_target_time];
	alarm.stby_ctime=my_Menu.last_selected_sub_option[standby_mode];

	my_Menu.rest_time   = my_Menu.last_selected_sub_option[interval_time];
	my_Menu.sigle_mode  = my_Menu.last_selected_sub_option[single_garm_mode];

	home.autoDetectEnabled = my_Menu.last_selected_sub_option[SMART_MODE];

	if(my_Menu.last_selected_sub_option[charge_mode])
		{
			FAST_CHARGE_ENABLE()
		}
		else
		{
			FAST_CHARGE_DISABLE()
		}
		CONFIG_TCA9535();


	store_val=5435;
	WF_100D_press.edited_pressure[1]=100;
	WF_100D_press.calib_mmhg_adc[0]=2016;
	WF_100D_press.calib_mmhg_adc[1]=2467;
}

void default_values_update()
{
	/* menu_settings */
	my_Menu.last_selected_sub_option[default_garment]=2;// calf
	my_Menu.last_selected_sub_option[single_garm_mode]=0;// normal mode
	my_Menu.last_selected_sub_option[interval_time]=0; // 36 sec
	my_Menu.last_selected_sub_option[SMART_MODE]=0; // off
	my_Menu.last_selected_sub_option[battery_Indication]=1;  // percentage
	my_Menu.last_selected_sub_option[default_time_display]=0; // elaplsed time;
	my_Menu.last_selected_sub_option[charge_mode]=0;// default charge
	my_Menu.last_selected_sub_option[default_target_time]=128; // 2 hours 8 mins
	my_Menu.last_selected_sub_option[standby_mode]=0;// off
	my_Menu.last_selected_sub_option[nibp_measure]=0; // dummy value

	EEPROM_datawrite(EEPROM_default_garment,my_Menu.last_selected_sub_option[default_garment], 1);
	EEPROM_datawrite(EEPROM_single_garm_mode,my_Menu.last_selected_sub_option[single_garm_mode], 1);
	EEPROM_datawrite(EEPROM_interval_time,my_Menu.last_selected_sub_option[interval_time], 1);
	EEPROM_datawrite(EEPROM_SMART_MODE,my_Menu.last_selected_sub_option[SMART_MODE], 1);
	EEPROM_datawrite(EEPROM_battery_Indication,my_Menu.last_selected_sub_option[battery_Indication], 1);
	EEPROM_datawrite(EEPROM_default_time_display,my_Menu.last_selected_sub_option[default_time_display], 1);
	EEPROM_datawrite(EEPROM_charge_mode,my_Menu.last_selected_sub_option[charge_mode], 1);
	EEPROM_datawrite(EEPROM_default_target_time,my_Menu.last_selected_sub_option[default_target_time], 2);
	EEPROM_datawrite(EEPROM_standby_mode,my_Menu.last_selected_sub_option[standby_mode], 1);
	EEPROM_datawrite(EEPROM_nibp_measure,my_Menu.last_selected_sub_option[nibp_measure], 1);

	/* service_settings */

	EEPROM_datawrite(EEPROM_last_saved_hour,10, 2);

	EEPROM_datawrite(EEPROM_current_version,123, 2);

	EEPROM_datawrite(EEPROM_mfd_Month,10, 1);
	EEPROM_datawrite(EEPROM_mfd_year,2025, 1);

	EEPROM_datawrite(EEPROM_serialNumber,004, 2);

	EEPROM_datawrite(EEPROM_lsd_Month,10, 1);
	EEPROM_datawrite(EEPROM_lsd_year,2025, 1);

    /*   */


   /* rtc date default setting

	 now.setRTCDateTime(29, 3, 2025,
			  23, 59, 50);  */

		/* rental hours */

	EEPROM_datawrite(EEPROM_total_hour_locked,9999, 2); // update new locked hour;
	EEPROM_datawrite(EEPROM_last_saved_hour_lock,0,2); // reset last used hour;
	EEPROM_datawrite(EEPROM_already_saved_min_lock,0,1); // reset last used min;
	EEPROM_datawrite(EEPROM_last_saved_hour_lock, 0, 2);
	EEPROM_datawrite(EEPROM_already_saved_min_lock, 0, 1);

	//uint32_t current_time = RTC_GetTime();
	// Convert to date-time structure
	//unix_to_datetime_acc(current_time, &current_date);

	now.getRTCDateTime(rtcDateTime);

	EEPROM_datawrite(EEPROM_TOTAL_LOCKED_DAYS,365, 2);
	EEPROM_datawrite(EEPROM_LOCKED_YEAR,rtcDateTime.year, 2);
	EEPROM_datawrite(EEPROM_LOCKED_DAY,rtcDateTime.day,1); //
	EEPROM_datawrite(EEPROM_LOCKED_MONTH,rtcDateTime.month,1); //

	/* pressure_calinration_settings */
	    store_val=5435;
		WF_100D_press.edited_pressure[1]=100;
		WF_100D_press.calib_mmhg_adc[0]=2000;
		WF_100D_press.calib_mmhg_adc[1]=2433;

		//  IO EXP DEF STATE

		MOTOR_VOLTAGE_MIN();
		LOAD_SW_DISABLE();
		FAST_CHARGE_DISABLE();
		RED_LED_DISABLE();
		GREEN_LED_DISABLE();
		CONFIG_TCA9535();

}
