/*
 * alarm_functions.h
 *
 *  Created on: 17-May-2025
 *      Author: Software4
 */
#ifndef ALARM_ERROR_MANAGER_H
#define ALARM_ERROR_MANAGER_H

#define MAX_PRESSURE 70//(PRESSURE_OFF_THRESHOLD+20)
#define MIN_PRESSURE 30//(PRESSURE_ON_THRESHOLD-20)

#define NO_GARMENT_PRESSURE 10
#define AL_GREEN_LED_ON   GREEN_LED_ENABLE() CONFIG_TCA9535();//GPIO->SET[0]|=1<<25;
#define AL_GREEN_LED_OFF    GREEN_LED_DISABLE() CONFIG_TCA9535();

#define AL_RED_LED_ON      RED_LED_ENABLE() CONFIG_TCA9535();//GPIO->SET[0]|=1<<26;
#define AL_RED_LED_OFF     RED_LED_DISABLE() CONFIG_TCA9535();//GPIO->CLR[0]|=1<<26;

enum class AlarmType {
    NONE,
    HIGH_PRESSURE,
    LOW_PRESSURE,
    WRONG_GARMENT,
    NO_GARMENT,
    NEAR_TARGET,
    BATTERY_LOW,
    STANDBY_MODE,
    FALL_DETECTED
};

enum class ErrorType {
    NONE,
    COMPRESSOR_FAILURE,
    SOLENOID_FAILURE,
    PRESSURE_SENSOR_FAILURE,
    BATTERY_FAILURE,
    LOW_VOLTAGE,
	BATTERY_ERR,
	EEPROM_FAILURE,
	RTC_FAILURE
};

class AlarmErrorManager {
public:
	uint8_t bootup();
	uint8_t checkConditions_uniform(uint16_t pressure,uint16_t inflation_counter );
	uint8_t checkConditions_sequential(uint16_t pressure,uint16_t inflation_counter );
	uint8_t al_err_stop_state();

	void goingto_standby_mode();
	void standby_mode_tohome();

	uint8_t err;
	uint16_t stby_time[3]={0,120,300};
	uint8_t stby_ctime;
	uint16_t stby_down;
	uint8_t al_led_blink;
	uint8_t btaldly;

    void reset();
    void muteBuzzer();
    bool isMuted() const;

    AlarmType getActiveAlarm() const;
    ErrorType getActiveError() const;

    AlarmType activeAlarm = AlarmType::NONE;
    ErrorType activeError = ErrorType::NONE;


public:

    unsigned long muteTimestamp = 0;

    void triggerAlarm(AlarmType type);
    void triggerError(ErrorType type);

    void clearAlarm();
    void clearError();

    void applyAlarmBehavior(AlarmType type);
    void applyErrorBehavior(ErrorType type);
    void OFF_AlarmBehavior(AlarmType type);
    void OFF_ErrorBehavior(ErrorType type);
    void PauseTherapy();
};


extern AlarmErrorManager alarm;
#endif // ALARM_ERROR_MANAGER_H
