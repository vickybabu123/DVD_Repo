/*
 * Service_Settings.h
 *
 *  Created on: 16-Jul-2025
 *      Author: Software4
 */
#include "Keypad.h"
#include "segment_header.h"
#include  "sound.h"
#include "Driver_Timer.h"
#include "I2C_Driver.h"
#include "power_functions.h"
#include "WF100D_Pressure_Sensor.h"
//#include "Inflation.h"
//#include "battery_24600.h"

#include <iostream>   // for std::cout, std::cin
//#include <string>     // for std::string
//#include <array>      // for std::array
//#include <cstdint>

#ifndef SERVICE_SETTINGS_H_
#define SERVICE_SETTINGS_H_

#define  ONE_HOUR_IN_MINUTE 60

extern uint8_t edit_blink;
extern uint16_t edit_blink_counter;

enum class ServiceOption : uint8_t { //Embedded systems, memory-constrained use
	UsageLockManager=0,
    UsedHours,
    Calibration,
    VersionDisplay,
    ManufactureDate,
    SerialNumber,
    LastServiceDate,
    BatteryHealth,
	RTC_EDIT,
    TOTAL  // Sentinel value to get total options
};

class ServiceMenuManager
{
private:
	bool loop=false;
	uint16_t already_saved_min = 0;    // Read last saved minutes from storage
	uint16_t last_saved_hour = 0;    // Read last saved hours
	uint32_t total_used_hour ;
	uint16_t mins ;


    ServiceOption currentOption;

    bool factory_display_flag=false;

    uint16_t current_version=7;
    uint8_t mfd_Month=7;
    uint8_t mfd_year=25;

    uint8_t lsd_Month=12;
    uint8_t lsd_year=26;

    uint16_t serialNumber=333;


    // Sub-settings data
   // int usedHours = 0;
    /*float lastCalibrationPressure = 102.5;
    std::string version = "v1.2.3";
    std::string manufactureDate = "2024-10-15";
   // std::string serialNumber = "SN12345678";
    std::string lastServiceDate = "2025-05-01";
    int batteryHealthPercent = 85;*/

	void displaySubSetting();
	void displayMainSetting();
	void editSubSetting();
	void previousOption();
	void nextOption();

	void serial_number_edit(uint16_t &number);
	void date_edit(uint8_t &month,uint8_t &year);

	uint16_t get_used_hours();

	 void load_service_data_to_EEPROM();
	 void read_service_datas_from_EEPROM();
	 void show_real_time();
	 void rtc_edit();

public:
		ServiceMenuManager() : currentOption(ServiceOption::UsageLockManager) {}

		uint16_t total_minutes;
		bool service_Flag=false;

		void run();
		void load_used_hours(uint16_t current_used_minute);

};

extern ServiceMenuManager service;

#endif /* SERVICE_SETTINGS_H_ */
