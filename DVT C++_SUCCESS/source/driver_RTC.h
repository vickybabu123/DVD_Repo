///*
// * driver_RTC.h
// *
// *  Created on: 03-Sep-2025
// *      Author: Software4
// */
//
//#ifndef DRIVER_RTC_H_
//#define DRIVER_RTC_H_
//
//#ifndef RTC_DRIVER_H
//#define RTC_DRIVER_H
//
//#include <stdint.h>
//#include <stdbool.h>
//
//// RTC Base Address
//#define RTC_BASE1 0x4002C000U
//
//// RTC Register Structure
//typedef struct {
//    volatile uint32_t CTRL;      // Control Register
//    volatile uint32_t MATCH;     // Match Register
//    volatile uint32_t COUNT;     // Counter Register
//    volatile uint32_t WAKE;      // Wake-up Timer Register
//    volatile uint32_t SUBSEC;    // Sub-second Counter
//    volatile uint32_t RESERVED[11];
//    volatile uint32_t GPREG[8];  // General Purpose Registers
//} RTC_Type1;
//
//// Date-time structure
//typedef struct
//{
//    uint32_t year;
//    uint32_t month;
//    uint32_t day;
//    uint32_t hour;
//    uint32_t minute;
//    uint32_t second;
//} date_time_t;
//
//extern date_time_t current_date;
//
//#define RTC1 ((RTC_Type1 *)RTC_BASE1)
//
//// Function Prototypes
//void RTC_Init(void);
//void RTC_Start(void);
//void RTC_Stop(void);
//void RTC_SetTime(uint32_t seconds);
//uint32_t RTC_GetTime(void);
//void RTC_SetAlarm(uint32_t alarm_seconds);
//void RTC_EnableAlarmInterrupt(bool enable);
//void RTC_EnableWakeupTimer(uint16_t milliseconds);
//void RTC_ClearInterruptFlags(void);
//bool RTC_IsAlarmTriggered(void);
//bool RTC_IsWakeupTriggered(void);
//void RTC_WriteBackupRegister(uint8_t reg_num, uint32_t data);
//uint32_t RTC_ReadBackupRegister(uint8_t reg_num);
//
//void RTC_SetDateTime(uint16_t year, uint8_t month, uint8_t day,
//                     uint8_t hour, uint8_t minute, uint8_t second);
//uint8_t is_leap_year(uint16_t year);
//
//uint32_t daysSinceEpoch(uint16_t year, uint8_t month, uint8_t day);
//int32_t daysBetweenDates(uint16_t year1, uint8_t month1, uint8_t day1,
//                        uint16_t year2, uint8_t month2, uint8_t day2);
//
//// Accurate Unix timestamp to date-time conversion
//void unix_to_datetime_acc(uint32_t unix_time, date_time_t *date);
//
//uint8_t is_leap_year(uint16_t year);
//
//#endif // RTC_DRIVER_H
//#endif /* DRIVER_RTC_H_ */
