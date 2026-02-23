///*
// * driver_RTC.cpp
// *
// *  Created on: 03-Sep-2025
// *      Author: Software4
// */
//
////#include "driver_RTC.h"
//#include "EXTERNAL_RTC.h"
///*******************************************************************************
// * Definitions
// ******************************************************************************/
//#include "fsl_clock.h"  // For clock configuration
//
//#define CUSTOM_EPOCH_YEAR 2025
//
//
//date_time_t current_date;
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
//// Calculate days since epoch for a given date (FIXED)
//
//uint32_t daysSinceEpoch(uint16_t year, uint8_t month, uint8_t day)
//{
//    static const uint16_t days_to_month[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
//
//    // Validate input
//    if (month < 1 || month > 12 || day < 1 || day > 31) {
//        return 0;
//    }
//
//    uint32_t total_days = (year - 1970) * 365;
//
//    // Add leap days CORRECTLY - count leap years from 1970 to year-1
//    total_days += ((year - 1) / 4) - (1969 / 4);
//    total_days -= ((year - 1) / 100) - (1969 / 100);
//    total_days += ((year - 1) / 400) - (1969 / 400);
//
//    // Add days for current year
//    total_days += days_to_month[month - 1];
//
//    if (month > 2 && is_leap_year(year))
//    {
//        total_days += 1; // Leap day
//    }
//
//    total_days += day - 1;
//
//    return total_days;
//}
//
//
//// Calculate days between two dates
//int32_t daysBetweenDates(uint16_t year1, uint8_t month1, uint8_t day1,
//                        uint16_t year2, uint8_t month2, uint8_t day2)
//{
//    uint32_t days1 = daysSinceEpoch(year1, month1, day1);
//    uint32_t days2 = daysSinceEpoch(year2, month2, day2);
//
//    if(days2>=days1)
//    {
//    	 return days2 - days1;
//    }
//    return 0;
//}
//
//// Function to convert date-time to Unix timestamp (corrected)
//uint32_t datetime_to_unix(uint16_t year, uint8_t month, uint8_t day,
//                         uint8_t hour, uint8_t minute, uint8_t second)
//{
//    static const uint16_t days_to_month[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
//
//    // Validate input
//    if (month < 1 || month > 12 || day < 1 || day > 31 ||
//        hour > 23 || minute > 59 || second > 59) {
//        return 0;
//    }
//
//    // Calculate total days since 1970
//    uint32_t total_days = (year - 1970) * 365;
//
//    // Add leap days
//    total_days += ((year - 1) / 4) - (1970 / 4);
//    total_days -= ((year - 1) / 100) - (1970 / 100);
//    total_days += ((year - 1) / 400) - (1970 / 400);
//
//    // Add days for current year
//    total_days += days_to_month[month - 1];
//    if (month > 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
//        total_days += 1; // Leap day
//    }
//    total_days += day - 1;
//
//    // Convert to seconds and add time of day
//    uint32_t unix_time = total_days * 86400UL;
//    unix_time += hour * 3600UL;
//    unix_time += minute * 60UL;
//    unix_time += second;
//
//    return unix_time;
//}
//
//// Accurate Unix timestamp to date-time conversion
//void unix_to_datetime_acc(uint32_t unix_time, date_time_t *date)
//{
//    static const uint8_t days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
//
//    // Extract time components
//    date->second = unix_time % 60;
//    uint32_t remaining = unix_time / 60;
//    date->minute = remaining % 60;
//    remaining /= 60;
//    date->hour = remaining % 24;
//    uint32_t days_since_epoch = remaining / 24;
//
//    // Calculate year
//    uint32_t year = 1970;
//    uint32_t days_in_year;
//
//    while (days_since_epoch >= (days_in_year = is_leap_year(year) ? 366 : 365)) {
//        days_since_epoch -= days_in_year;
//        year++;
//    }
//    date->year = year;
//
//    // Calculate month and day
//    uint8_t month = 0;
//    uint8_t feb_days = is_leap_year(year) ? 29 : 28;
//
//    while (month < 12) {
//        uint8_t dim = days_in_month[month];
//        if (month == 1) dim = feb_days;
//
//        if (days_since_epoch < dim) {
//            break;
//        }
//        days_since_epoch -= dim;
//        month++;
//    }
//
//    date->month = month + 1;
//    date->day = days_since_epoch + 1;
//}
//
//// Helper function to check leap year
//uint8_t is_leap_year(uint16_t year)
//{
//    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
//}
//
//// Updated RTC set function with proper validation
//void RTC_SetDateTime(uint16_t year, uint8_t month, uint8_t day,
//                     uint8_t hour, uint8_t minute, uint8_t second)
//{
//    // Validate input format
//    if (month < 1 || month > 12 || day < 1 || day > 31 ||
//        hour > 23 || minute > 59 || second > 59) {
//        ////PRINTF("Error: Invalid date/time format\r\n");
//        return;
//    }
//
//    // Validate against base date (May 28, 2025)
//    uint32_t input_time = datetime_to_unix(year, month, day, hour, minute, second);
//    uint32_t base_time = datetime_to_unix(2025, 5, 28, 0, 0, 0);
//
//    if (input_time < base_time) {
//        ////PRINTF("Error: Date must be on or after May 28, 2025\r\n");
//        return;
//    }
//
//    // Stop RTC before setting time
//    RTC_Stop();
//    RTC_SetTime(input_time);
//    RTC_Start();
//
//    //PRINTF("Time set to: %02u-%02u-%04u %02u:%02u:%02u\r\n",
//           //day, month, year, hour, minute, second);
//}
//
//void RTC_Init(void)
//{
//    // 1. Enable RTC1 clock in SYSCON
//    CLOCK_EnableClock(kCLOCK_Rtc);
//
//    // 2. Release RTC1 from software reset
//    RTC1->CTRL &= ~(1U << 0);  // Clear SWRESET bit
//
//    // 3. Wait for reset to complete
//    while (RTC1->CTRL & (1U << 0)) {
//        // Wait for reset to clear
//    }
//
//    // 4. Configure RTC1 oscillator (enable and use crystal)
//    RTC1->CTRL &= ~(1U << 8);   // Power up oscillator (clear RTC_OSC_PD)
//    RTC1->CTRL &= ~(1U << 9);   // Use crystal oscillator (clear RTC_OSC_BYPASS)
//
//    // 5. Enable RTC1 but don't start counting yet
//    RTC1->CTRL &= ~(1U << 7);   // Ensure RTC1 is disabled for configuration
//}
//
//void RTC_Start(void)
//{
//    // Enable RTC1 1Hz clock and start counting
//    RTC1->CTRL |= (1U << 7);    // Set RTC_EN bit
//}
//
//void RTC_Stop(void)
//{
//    // Disable RTC1
//    RTC1->CTRL &= ~(1U << 7);   // Clear RTC_EN bit
//}
//
//void RTC_SetTime(uint32_t seconds)
//{
//    // Stop RTC1 before setting time
//    RTC_Stop();
//
//    // Set counter value
//    RTC1->COUNT = seconds;
//
//    // Restart RTC1
//    RTC_Start();
//}
//
//uint32_t RTC_GetTime(void)
//{
//    uint32_t time1, time2;
//
//    // Read twice to ensure consistent value (avoid rollover during read)
//    do {
//        time1 = RTC1->COUNT;
//        time2 = RTC1->COUNT;
//    } while (time1 != time2);
//
//    return time1;
//}
//
//void RTC_SetAlarm(uint32_t alarm_seconds)
//{
//    RTC1->MATCH = alarm_seconds;
//}
//
//void RTC_EnableAlarmInterrupt(bool enable)
//{
//    if (enable) {
//        // Enable alarm interrupt in NVIC (implementation depends on your CMSIS version)
//        NVIC_EnableIRQ(RTC_IRQn);
//        // Set priority if needed
//        NVIC_SetPriority(RTC_IRQn, 3);
//    } else {
//        NVIC_DisableIRQ(RTC_IRQn);
//    }
//}
//
//void RTC_EnableWakeupTimer(uint16_t milliseconds)
//{
//    // Enable 1kHz clock for wake-up timer
//    RTC1->CTRL |= (1U << 6);    // Set RTC1KHZ_EN bit
//
//    // Set wake-up timer value (max 65535 ms)
//    if (milliseconds > 0) {
//        RTC1->WAKE = milliseconds;
//    }
//}
//
//void RTC_ClearInterruptFlags(void)
//{
//    // Clear alarm flag
//    if (RTC1->CTRL & (1U << 2)) {
//        RTC1->CTRL |= (1U << 2);  // Write 1 to clear
//    }
//
//    // Clear wake-up timer flag
//    if (RTC1->CTRL & (1U << 3)) {
//        RTC1->CTRL |= (1U << 3);  // Write 1 to clear
//    }
//}
//
//bool RTC_IsAlarmTriggered(void)
//{
//    return (RTC1->CTRL & (1U << 2)) != 0;
//}
//
//bool RTC_IsWakeupTriggered(void)
//{
//    return (RTC1->CTRL & (1U << 3)) != 0;
//}
//
//void RTC_WriteBackupRegister(uint8_t reg_num, uint32_t data)
//{
//    if (reg_num < 8) {
//        RTC1->GPREG[reg_num] = data;
//    }
//}
//
//uint32_t RTC_ReadBackupRegister(uint8_t reg_num)
//{
//    if (reg_num < 8) {
//        return RTC1->GPREG[reg_num];
//    }
//    return 0;
//}
//
//
//
