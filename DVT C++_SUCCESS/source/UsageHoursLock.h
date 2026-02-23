/*
 * UsageHoursLock.hpp
 *
 *  Created on: 21-Aug-2025
 *      Author: Software4
 */
#ifndef USAGELOCKMANAGER_H
#define USAGELOCKMANAGER_H

#include <stdint.h>


// External EEPROM functions
extern uint32_t EEPROM_datawrite(uint16_t addrs, uint32_t data, uint16_t bytes_val);
extern uint32_t EEPROM_dataread(uint16_t addrs, uint16_t bytes_val);

enum class AppState
{
    SHOW_USAGE,
    PASSWORD_EDIT,
    HOURS_EDIT
};

class UsageLockManager
{
public:
    UsageLockManager();

    //void run();   // Main state machine runner
    void load();  // Load from EEPROM
    void save();  // Save to EEPROM

public:
    uint8_t already_saved_min = 0;    // Read last saved minutes from storage
    uint16_t last_saved_hour = 0;    // Read last saved hours

    uint16_t useddays;
    uint16_t T_lockedays;
    uint16_t remaining_days;

    uint8_t  locked_day;
	uint8_t  locked_month;
	uint16_t  locked_year;

    uint16_t usedHours;
    uint16_t lockHours;
    uint16_t remaining_hrs;
    uint16_t edittargetHours;
    uint16_t password;      // Stored 4-digit password
    uint16_t e_password;      // Stored 4-digit password
    AppState currentState;
    uint16_t hour;
    uint16_t mins;

    // Internal helpers
    bool is_locked();
    void showUsage();
    void passwordEdit();
    void hoursEdit();

    void load_lock_used_hours(uint16_t current_used_minute);
    bool verifyPassword(uint16_t enteredPassword) const;

    void password_edit(uint16_t &number);
    void hour_edit(uint16_t &hour);

    void showUsage_days();
    void days_edit(uint16_t &days);
};

extern UsageLockManager lockMgr;

#endif // USAGE_LOCK_MANAGER_H

