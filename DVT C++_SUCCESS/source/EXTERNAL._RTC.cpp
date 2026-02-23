/*
 * EXTERNAL._RTC.cpp
 *
 *  Created on: 16-Sep-2025
 *      Author: Software4
 */

#include "LPC55S16.h"
#include "stdio.h"
#include "fsl_clock.h"
#include "I2C_Driver.h"
#include "Driver_Timer.h"
#include "EXTERNAL_RTC.h"


ExternalRTC::DateTime rtcDateTime;

ExternalRTC now;

#define I2C_SLAVE_RTC_ADD	0XD0//0xA8
#define WRITE_BIT_3			0x00
#define READ_BIT_2			0x01



ExternalRTC::ExternalRTC()
{
    // Optionally init I2C bus
}
void ExternalRTC::INIT_ExternalRTC()
{

    // Optionally init I2C bus
}

void ExternalRTC::i2cStart(uint8_t rw_bit)
{
    uint16_t hold_time = 0;
    while ((I2C7->STAT & 0x01U) == 0)
    {
        if (++hold_time > 1000)
        {
            I2C7->MSTCTL = 0x04U; // stop
            break;
        }
    }

    I2C7->MSTDAT = I2C_SLAVE_ADDR | rw_bit;
    I2C7->MSTCTL = 0x02U; // start
}


void ExternalRTC::i2cStop()
{
    uint16_t hold_time = 0;

    while ((I2C7->STAT & 0x01U) == 0)
    {
        if (++hold_time > 1000) break;
    }

    I2C7->MSTCTL = 0x04U;
}

uint32_t ExternalRTC::dataWrite(uint8_t addrs1, uint8_t data, uint16_t bytes_val)
{
	uint32_t device_addr1 = addrs1;
		uint16_t no_of_write_byte = 3;		//+2 count is for address bytes(msb and lsb)
		uint8_t re_write_count = 0;
		uint8_t byte_count = 0, total_bytes = 0;
		//uint8_t data_byte[6] = {0, 0, 0, 0, 0, 0};
		uint8_t data_write_byte[3] = {0, 0, 0};
		uint8_t Read_Write_Error = 0;
		uint32_t hold_time = 0;

		delay_100us(10);


		if((device_addr1 >= 255) && (bytes_val > 1))
				{
			    	Read_Write_Error = 1;
				    //Error_flag=1;
				}
			//    Error_flag=0;
		for(total_bytes = 0; ((total_bytes < bytes_val) && !Read_Write_Error); total_bytes++)
				{
				//For consecutive write operation device address msb and lsb also send in data_byte buffer
						data_write_byte[0] = (device_addr1>> 0) & 0xFF;
						data_write_byte[1] = (data>> 0) & 0xFF;


				i2cStart(WRITE_BIT);

				for(byte_count = 1; ((byte_count < no_of_write_byte) && !Read_Write_Error); byte_count++)
						{
							hold_time = 0;
							//Waiting to enable the MSTPENDING bit to be set internally in status register
							//				then only write possible in MSTCTL register
							while((I2C7->STAT & 0x01U) == 0)
									{
									hold_time++;
									if(hold_time > 1000)
											{
											hold_time = 0;
											break;
											}
									}
							//			PRINTF("write hold_time %d\n", hold_time);
									if(I2C7->STAT == 0x805U)	//Checks MASTER ready to transmitt or not
									{
										I2C7->MSTDAT = data_write_byte[byte_count-1];
										I2C7->MSTCTL = 0x01U;
									}
									else
									{
										i2cStop();
										delay_100us(50);
										INIT_ExternalRTC();
										delay_100us(50);
										byte_count = 0;
										re_write_count++;				//For re-starting and writing the data_bytes from the start byte
										if(re_write_count > 4)
										{
											Read_Write_Error = 1;	//After attempting 5 re-writes return no_of_write_byte as 0

									//	Error_flag=1;
										}
										//Error_flag=0;
										i2cStart(WRITE_BIT);
									}

							//This 25micro seconds delay is needed for writing sequential 4 byte data without skipping the data bytes
							//			in case 24LC516 IC has no pull up resisitor in it
							//					delay25us()
						}
				i2cStop();
				delay_100us(100);
				if(device_addr1 < 65535)
				//	if(device_addr1 < 4294967296)

						{
					device_addr1++;
						}
				else
						{
						Read_Write_Error = 1;
						//Error_flag=1;
						}
			//	Error_flag=0;
				//This 3 milli seconds delay is needed for writing continuous i2c_datawrite (data with diff eeprom address)
				//			without skipping the next i2c_datawrite becaz of MSTPENDING bit in I2C->STAT register is disabled
				//			have to be enable then only I2C->MSTCTL send start makes an effect if not it return error
		//		delay3ms();
				}
		no_of_write_byte = byte_count;//no of bytes successfully written

	//	GPIO->SET[1]|=1<<15;   		//Always set the CE pin for Charging otherwise it affect the EEPROM while Self Test

	//	GPIO->SET[1]|=1<<22;


	//	GPIO->CLR[1]|=1<<22;
	return no_of_write_byte;
}



uint32_t ExternalRTC::dataRead(uint8_t addrs, uint16_t byte_val)
{

		uint8_t addrs_count = 2, re_read_limit = 0;
		uint8_t Read_Write_Error = 0;
		uint8_t byte_count = 0;
		uint8_t re_write_limit = 0;	//For re-writing address byte
		uint32_t read_value = 0, hold_time = 0;
		uint8_t data_byte[4] = {0, 0, 0, 0}, addr_byte[2] = {0, 0};

		//	GPIO->CLR[1]|=1<<15;
		delay_100us(10);
		//addr_byte[0] = (addrs >> 8) & 0xFF;
		addr_byte[0] = (addrs >> 0) & 0xFF;

		if((addrs >= 255) && (byte_val > 1))
				{
				Read_Write_Error = 1;
				//Error_flag=1;
				}
		//	Error_flag=0;
		i2cStart(WRITE_BIT);

		for(byte_count = 1; ((byte_count < addrs_count) && !Read_Write_Error); byte_count++)
				{
				//Waiting to enable the MSTPENDING bit to be set internally in status register
				//				then only write possible in MSTCTL register
				while((I2C7->STAT & 0x01U) == 0)
						{
						hold_time++;
						if(hold_time > 50000)
								{
								hold_time = 0;
								break;
								}
						}
				//		PRINTF("write hold_time %d\n", hold_time);
				if(I2C7->STAT == 0x805U)	//Checks MASTER ready to transmitt or not
						{
							I2C7->MSTDAT = addr_byte[byte_count-1];		//Writing address bytes as msb and lsb
							I2C7->MSTCTL = 0x01U;
							//p_error_flag=0;
							rtc_error_flag=0;
						}
				else
						{
						i2cStop();
						delay_100us(50);
						INIT_ExternalRTC();
						delay_100us(50);
						re_write_limit++;
						byte_count = 0;
						if(re_write_limit > 4)
								{
									Read_Write_Error = 1;
									rtc_error_flag=1;
							//	Error_flag=1;
								//p_error_flag=1;
								}
					//	Error_flag=0;
						i2cStart(WRITE_BIT);
						}
				}

		i2cStart(READ_BIT);
		hold_time = 0;
		for(byte_count = 1; ((byte_count < (byte_val+1)) && !Read_Write_Error); byte_count++)
				{
				//Waiting to enable the MSTPENDING bit to be set internally in status register
				//then only write possible in MSTCTL register
				while((I2C7->STAT & 0x01U) == 0)
						{
						hold_time++;
						if(hold_time > 50000)
								{
								hold_time = 0;
								break;
								}
						}
				//		PRINTF("write hold_time %d\n", hold_time);
				if(I2C7->STAT == 0x803U)	//Checks MASTER ready to receive or not
						{
							data_byte[byte_count-1] = I2C7->MSTDAT;
							I2C7->MSTCTL = 0x01U;
							rtc_error_flag=0;
						}
				else
						{
						i2cStop();
						delay_100us(10);
						delay_100us(50);
						INIT_ExternalRTC();
						delay_100us(50);
						if(re_read_limit > 4)
								{
									Read_Write_Error = 1;
									//Error_flag=1;
									rtc_error_flag=1;
								}
					//	Error_flag=0;
						re_read_limit++;
						byte_count = 0;
						//Re-send start condition with read bit if master is other than pending and receive status
						i2cStart(READ_BIT);
						}
				}
		i2cStop();
		read_value = 0;

		//(((byte_val-1)-byte_count)*8) - logic is for shifting data_byte values and retun as a complete no of  bytes readed
		//				here (bytes_val - 1) - is for 0 to 3(if 4 bytes) - no. of bytes - 1
		//				(- byte_count) - is for getting 0 when writing msb as first byte
		//				* 8 means left shifting 8 bytes from actual byte value
		for(byte_count = 0; byte_count < byte_val; byte_count++)
				{
				read_value = read_value + ((uint32_t)data_byte[byte_count]<<(((byte_val-1)-byte_count)*8));
				//		PRINTF("0x%2x\t", data_byte[byte_count]);
				}
		//	PRINTF("\r\n\r\n");



		return read_value;
}


void ExternalRTC::enableTrickleCharge()
{
    dataWrite(0x08, 0x20, 1);
}


// Convert decimal (0..99) to BCD byte (0x00..0x99)
static inline uint8_t dec_to_bcd(uint8_t val)
{
    return (uint8_t)(((val / 10) << 4) | (val % 10));
}

// Convert BCD byte (0x00..0x99) to decimal (0..99)
static inline uint8_t bcd_to_dec(uint8_t bcd)
{
    return (uint8_t)(((bcd >> 4) * 10) + (bcd & 0x0F));
}

void ExternalRTC::setRTCDateTime(uint8_t day, uint8_t month, uint16_t year,
                                 uint8_t hour, uint8_t minute, uint8_t second)
{
    // Sanity checks for basic ranges
    if (day == 0 || day > 31) day = 1;
    if (month == 0 || month > 12) month = 1;
    if (hour > 23) hour = 0;
    if (minute > 59) minute = 0;
    if (second > 59) second = 0;

    // **NEW: Validate specific month-day combinations**
    if (month == 2) { // February
        uint8_t maxDays = isLeapYear(year) ? 29 : 28;
        if (day > maxDays) day = maxDays; // Clamp to valid value
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11) {
        // Months with 30 days
        if (day > 30) day = 30;
    }

    uint8_t yr_bcd   = dec_to_bcd(year % 100);
    uint8_t hour_bcd = dec_to_bcd(hour);

    if (year >= 2100) {
        hour_bcd |= 0xC0; // set CENT_EN + CENT
    } else {
        hour_bcd &= ~(0xC0);
    }

    dataWrite(0x00, dec_to_bcd(second), 1); delay_ms(2);
    dataWrite(0x01, dec_to_bcd(minute), 1); delay_ms(2);
    dataWrite(0x02, hour_bcd, 1);           delay_ms(2);
    dataWrite(0x04, dec_to_bcd(day), 1);    delay_ms(2);
    dataWrite(0x05, dec_to_bcd(month), 1);  delay_ms(2);
    dataWrite(0x06, yr_bcd, 1);             delay_ms(2);
}


void ExternalRTC::getRTCDateTime(DateTime& dt)
{
    uint8_t hour_reg = 0;

    dt.second = bcdToDec(dataRead(0x00, 1));
    delay_ms(2);
    dt.minute = bcdToDec(dataRead(0x01, 1));
    delay_ms(2);
    hour_reg  = dataRead(0x02, 1);
    delay_ms(2);

    dt.hour   = bcdToDec(hour_reg & 0x3F);

    dt.day    = bcdToDec(dataRead(0x04, 1)); delay_ms(2);
    dt.month  = bcdToDec(dataRead(0x05, 1)); delay_ms(2);
    dt.year   = bcdToDec(dataRead(0x06, 1));

    if (hour_reg & 0x80)
    {
        dt.year += (hour_reg & 0x40) ? 2100 : 2000;
    }
    else
    {
        dt.year += 2000;
    }

    // sanity checks
    if (dt.second > 59) dt.second = 0;
    if (dt.minute > 59) dt.minute = 0;
    if (dt.hour   > 23) dt.hour   = 0;
    if (dt.day == 0 || dt.day > 31) dt.day = 1;
    if (dt.month == 0 || dt.month > 12) dt.month = 1;
}

// --- Helpers ---
inline uint8_t ExternalRTC::decToBcd(uint8_t val)
{
    return static_cast<uint8_t>(((val / 10) << 4) | (val % 10));
}

inline uint8_t ExternalRTC::bcdToDec(uint8_t bcd)
{
    return static_cast<uint8_t>(((bcd >> 4) * 10) + (bcd & 0x0F));
}

bool ExternalRTC::isLeapYear(uint16_t year)
{
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

constexpr uint32_t ExternalRTC::daysSinceEpoch(uint16_t year, uint8_t month, uint8_t day)
{

	    constexpr uint16_t days_to_month[12] =
	        {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};


    if (month < 1 || month > 12 || day < 1 || day > 31) return 0;

    uint32_t total_days = (year - 1970) * 365;
    total_days += ((year - 1) / 4) - (1969 / 4);
    total_days -= ((year - 1) / 100) - (1969 / 100);
    total_days += ((year - 1) / 400) - (1969 / 400);

    total_days += days_to_month[month - 1];
    if (month > 2 && isLeapYear(year)) total_days += 1;

    total_days += day - 1;
    return total_days;
}

// Calculate days between two dates
int32_t ExternalRTC::daysBetweenDates(uint8_t day1, uint8_t month1, uint16_t year1,
                                      const DateTime& d2)
{
    uint32_t days1 = daysSinceEpoch(year1, month1, day1);
    uint32_t days2 = daysSinceEpoch(d2.year, d2.month, d2.day);
    return (days2 >= days1) ? (days2 - days1) : 0;
}
