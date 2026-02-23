/*
 * menu_settings.h
 *
 *  Created on: 10-Jul-2025
 *      Author: Software4
 */
#include "LPC55S16.h"

#ifndef MENU_SETTINGS_H_
#define MENU_SETTINGS_H_





#endif /* MENU_SETTINGS_H_ */

//#define MENU_TOTAL   9
#define HOURS_99  5940
enum menu
{
    default_garment = 0,        // Default garment selection
    single_garm_mode,           // Single garment or dual mode
    interval_time,              // Time between sessions
	SMART_MODE,
	battery_Indication,         // Battery % or level indicator
    default_time_display,       // Default time shown on screen
    charge_mode,                // Charging speed or default
    default_target_time,        // Preset therapy duration
    standby_mode,               // Standby/auto power-saving
    nibp_measure,               // NIBP module interface
	UsageLockManager_s,
    MENU_TOTAL                  // Count of all menu entries
};
class Menu_Setting
{
  public:

	// Constructor to initialize arrays (optional)
	Menu_Setting()
	{
		sub_OPT_LIM[default_garment]=0;

		sub_OPT_LIM[single_garm_mode]=3;
		sub_OPT_LIM[interval_time]=5;
		sub_OPT_LIM[SMART_MODE]=2;
		sub_OPT_LIM[battery_Indication]=2;
		sub_OPT_LIM[default_time_display]=3;
		sub_OPT_LIM[charge_mode]=2;
		sub_OPT_LIM[default_target_time]=0;
		sub_OPT_LIM[standby_mode]=3;
		sub_OPT_LIM[nibp_measure]=0;
		//sub_OPT_LIM[UsageLockManager_s]=0;

		break_time[0]=12;
		break_time[1]=24;
		break_time[2]=36;
		break_time[3]=48;
		break_time[4]=60;
	}
	       void func();
 // private:
	    void initialization();
	    void update_screen();
		void handle_keys();
		void display_update();
		void eeprom_update();
		void default_gram_disp();
		void single_garment_mode();
		void intervel_time();
		void battery_indication();
		void defult_time_disp();
		void charging_mode_disp();
		void dafult_therapytime_disp();
		void standbymode_display();
		void nibp_Disp();
		void smart_mode();
		void rental_disp();

		void update_selection();
		void loadFromEEPROM();
		void def_ThrepyHandle_keys();


		uint8_t main_scroll;
		uint8_t selected_option ;
		bool update_flag;
		bool main_menu_display_flag;
		bool edit_loop=false;
		bool menu_Flag=false;
		bool battery_per=false;
		uint8_t rest_time=0;
		uint8_t sigle_mode=0;
		uint8_t sub_OPT_LIM[MENU_TOTAL ];
		uint8_t break_time[5];
		uint16_t last_selected_sub_option[MENU_TOTAL ] = {0}; // default all to first option

		uint8_t hour ;
		uint8_t mins ;
		uint16_t total_minutes;

		bool loop=false;
};

extern Menu_Setting my_Menu;


