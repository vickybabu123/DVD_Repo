/*
 * EXTERNAL_RTC.h
 *
 *  Created on: 16-Sep-2025
 *      Author: Software4
 */

#ifndef EXTERNAL_RTC_H_
#define EXTERNAL_RTC_H_

class ExternalRTC
{
	public:

		struct DateTime
		{
			uint8_t second{0};
			uint8_t minute{0};
			uint8_t hour{0};
			uint8_t day{1};
			uint8_t month{1};
			uint16_t year{2000};
		};

		uint8_t rtc_error_flag;

		ExternalRTC();  // constructor

		void INIT_ExternalRTC();

		void setRTCDateTime(uint8_t day, uint8_t month, uint16_t year,
		                                 uint8_t hour, uint8_t minute, uint8_t second);

		void getRTCDateTime(DateTime& dt);

		void enableTrickleCharge();

		// New overload
		static int32_t daysBetweenDates(uint8_t day1, uint8_t month1, uint16_t year1,
		                                    const DateTime& d2);

		private:
			// --- Low-level I2C functions ---
			void i2cStart(uint8_t rw_bit);
			void i2cStop();
			uint32_t dataWrite(uint8_t addrs1, uint8_t data, uint16_t bytes_val);
			uint32_t dataRead(uint8_t addrs, uint16_t byte_val);

			// --- Helper functions ---
			static inline uint8_t decToBcd(uint8_t val);
			static inline uint8_t bcdToDec(uint8_t bcd);
			static bool isLeapYear(uint16_t year);
			static constexpr uint32_t daysSinceEpoch(uint16_t year, uint8_t month, uint8_t day);

			// --- Constants ---
			static constexpr uint8_t I2C_SLAVE_ADDR = 0xD0;
			static constexpr uint8_t WRITE_BIT = 0x00;
			static constexpr uint8_t READ_BIT  = 0x01;
};

extern ExternalRTC::DateTime rtcDateTime;

extern ExternalRTC now;

#endif /* EXTERNAL_RTC_H_ */
