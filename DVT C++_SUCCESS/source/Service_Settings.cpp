/*
 * Service_Settings.cpp
 *
 *  Created on: 16-Jul-2025
 *      Author: Software4
 */
#include "Service_Settings.h"
#include "battery_24600.h"
#include "UsageHoursLock.h"
//#include "driver_RTC.h"
#include "EXTERNAL_RTC.h"

ServiceMenuManager service;

uint8_t edit_blink;
uint16_t edit_blink_counter;

void rtc_time_edit( uint8_t &hour, uint8_t &minute);
void day_month_edit(uint8_t &day,uint8_t &month);
void year_edit(uint16_t &year);

void ServiceMenuManager::nextOption()
    {
        currentOption = static_cast<ServiceOption>(
            (static_cast<int>(currentOption) + 1) % static_cast<int>(ServiceOption::TOTAL));
    }

void ServiceMenuManager::previousOption()
    {
        int current = static_cast<int>(currentOption);
        current = (current - 1 + static_cast<int>(ServiceOption::TOTAL)) % static_cast<int>(ServiceOption::TOTAL);
        currentOption = static_cast<ServiceOption>(current);
    }

void ServiceMenuManager::displayMainSetting()
    {
			const char* optionNumber[ static_cast<size_t>(ServiceOption::TOTAL)] =
					{
						"01",
						"02",
						"03",
						"04",
						"05",
						"06",
						"07",
						"08",
						"09"

					};
			const char* optionNames[ static_cast<size_t>(ServiceOption::TOTAL)] =
			{
				"rental",
				"      ",
				" -  - ",
				"  ver ",
				"PKDdAt",
				"  Sno ",
				"SEr   ",
				"Battry",
				"Rtc   "
			};

			COLON_OFF();
			HOUR_OFF();
			MIN_OFF();
			PRESSURE_OFF();
			SLASH_OFF();
			REMAIN_OFF();

			print_string(7,"    ");

			if(currentOption == ServiceOption::UsedHours)
			{
				print_string(7,"used");
				HOUR_ON();
			}
			else if(currentOption == ServiceOption::Calibration)
			{
				PRESSURE_ON();
				SLASH_ON();
				print_string(7,"CALB");
			}
			else if(currentOption == ServiceOption::SerialNumber)
			{
				SLASH_ON();
			}

			print_string(1,optionNames[static_cast<size_t>(currentOption)]);
			print_string(11,optionNumber[static_cast<size_t>(currentOption)]);
    }

void ServiceMenuManager::displaySubSetting()
    {
        std::cout << "Sub Display: ";
        switch (currentOption)
        {
            case ServiceOption::UsedHours:
											{
												total_used_hour=get_used_hours();
												COLON_OFF();
												print_time(total_used_hour,6, 0, 0, 1);
											}
											break;

            case ServiceOption::Calibration:
											{

											}
											break;
            case ServiceOption::VersionDisplay:
            								{
            									COLON_OFF();
            									//print_string(7,"0001");
            									print_time(current_version,4, 0, 0, 7);
            								}
											break;
            case ServiceOption::ManufactureDate:
											{

												print_time(mfd_Month,2, 0, 0, 7);
												COLON_ON();
												print_time(mfd_year,2, 0, 0, 9);

											}

											break;
            case ServiceOption::SerialNumber:
											{


												print_time(serialNumber,4, 0, 0, 7);

											}
											break;

            case ServiceOption::LastServiceDate:
											{

												print_time(lsd_Month,2, 0, 0, 7);
												COLON_ON();
												print_time(lsd_year,2, 0, 0, 9);
											}
											break;

            case ServiceOption::BatteryHealth:
            	print_number(100,3, 0, 0, 8);
                break;

            case ServiceOption::UsageLockManager:
            							{

            								lockMgr.showUsage_days();
            							}

										break;
            case ServiceOption::RTC_EDIT:
										{
											show_real_time();
										}

										break;
            default:
              //  std::cout << "Unknown";
                break;
        }
       // std::cout << "\n";
    }

void ServiceMenuManager::editSubSetting()
    {
        switch (currentOption)
        {
            case ServiceOption::Calibration:
            {
            	beep(2);
            	WF_100D_press.run();
                 break;
            }
            case ServiceOption::ManufactureDate:
            {
            	beep(2);
            	date_edit(mfd_Month,mfd_year);
                break;
            }
            case ServiceOption::SerialNumber:
            {
            	beep(2);
            	serial_number_edit(serialNumber);

                break;
            }
            case ServiceOption::LastServiceDate:
            {
            	beep(2);
            	date_edit(lsd_Month,lsd_year);
                break;
            }
            case ServiceOption::UsageLockManager:
			   {
				beep(2);
				lockMgr.passwordEdit();
				   break;
			   }
            case ServiceOption::RTC_EDIT:
				{
					rtc_edit();
				}

				break;
            default:
            	beep(2);delay_ms(80);beep(1);delay_ms(80);beep(2);
                break;
        }
    }

void ServiceMenuManager::show_real_time()
{
	//uint32_t current_time = RTC_GetTime();
	 now.getRTCDateTime(rtcDateTime);
	// Convert to date-time structure
	//unix_to_datetime_acc(current_time, &current_date);

	print_time(rtcDateTime.hour,2, 0, 0, 7);
	HOUR_ON();
	COLON_ON();
	MIN_ON();
	print_time(rtcDateTime.minute,2, 0, 0, 9);
}

void ServiceMenuManager::rtc_edit()
{
	// time_edit
	 rtc_time_edit(rtcDateTime.hour,rtcDateTime.minute);

	 if(device_on_flag)day_month_edit(rtcDateTime.day,rtcDateTime.month);

	 if(device_on_flag) year_edit(rtcDateTime.year);

	 rtcDateTime.second=0;

	 // Set specific date and time: December 4, 2025, 14:30:00

	 if(device_on_flag)
		 now.setRTCDateTime(rtcDateTime.day, rtcDateTime.month, rtcDateTime.year,
				 rtcDateTime.hour, rtcDateTime.minute, rtcDateTime.second);
/*RTC_SetDateTime(current_date.year, current_date.month, current_date.day,
				current_date.hour, current_date.minute, current_date.second);*/
    // date edit
}
void year_edit(uint16_t &year)
{
	                uint8_t loop=true;

		        	uint8_t pos=0;

		    		uint16_t temp_number=year;

		        	uint8_t digit[4]={0,0,0,0};

		        	SLASH_OFF();
					HOUR_OFF();
					COLON_OFF();
					MIN_OFF();

		        	print_string(1,"year  ");
		        	SLASH_OFF();
		        	print_time(temp_number,4, 0, 0, 7);

					digit[0] = temp_number % 10;     //
					temp_number = temp_number / 10;  //

					digit[1] = temp_number % 10;     //
					temp_number = temp_number / 10;  //

					digit[2] = temp_number % 10;     //
					temp_number = temp_number / 10;  //

					digit[3] = temp_number % 10;     //

					temp_number=year;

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

		        										 while(KEY.value);
		        										break;
		        									//case 'q':
		        									case MUTE_KEY:
		        										loop=0;
		        										beep(1);
		        										while(KEY.value);
		        										break;

		        									case START_STOP_KEY:
		        									{
		        										year=temp_number;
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

void day_month_edit(uint8_t &day,uint8_t &month)
{
    uint8_t loop=true;

	        	uint8_t pos=0;

	    		uint16_t temp_number=(day*100)+month;

	        	uint8_t digit[4]={0,0,0,0};

				HOUR_OFF();
				COLON_OFF();
				MIN_OFF();
				SLASH_ON();

	        	print_string(1,"daynon");

	        	print_time(temp_number,4, 0, 0, 7);

				digit[0] = temp_number % 10;     //
				temp_number = temp_number / 10;  //

				digit[1] = temp_number % 10;     //
				temp_number = temp_number / 10;  //

				digit[2] = temp_number % 10;     //
				temp_number = temp_number / 10;  //

				digit[3] = temp_number % 10;     //

				temp_number=(day*100)+month;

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

	        										 while(KEY.value);
	        										break;
	        									//case 'q':
	        									case MUTE_KEY:
	        										loop=0;
	        										beep(1);
	        										while(KEY.value);
	        										break;

	        									case START_STOP_KEY:
	        									{
	        										day=   temp_number / 100;
	        										month= temp_number %100;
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
void rtc_time_edit( uint8_t &hour, uint8_t &minute)
{
	            uint8_t loop=true;

	        	uint8_t pos=0;

	    		uint16_t temp_number=(hour*100)+minute;

	        	uint8_t digit[4]={0,0,0,0};
	        	SLASH_OFF();
				HOUR_ON();
				COLON_ON();
				MIN_ON();


	        	print_string(1,"clock  ");

	        	print_time(temp_number,4, 0, 0, 7);

				digit[0] = temp_number % 10;     //
				temp_number = temp_number / 10;  //

				digit[1] = temp_number % 10;     //
				temp_number = temp_number / 10;  //

				digit[2] = temp_number % 10;     //
				temp_number = temp_number / 10;  //

				digit[3] = temp_number % 10;     //

				temp_number=(hour*100)+minute;
				beep(2);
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
	        										 beep(2);
	        										 while(KEY.value);
	        										break;
	        									//case 'q':
	        									case MUTE_KEY:
	        										loop=0;
	        										beep(1);
	        										while(KEY.value);
	        										break;

	        									case START_STOP_KEY:
	        									{
	        										hour=   temp_number / 100;
	        										minute= temp_number %100;
	        										COLON_OFF();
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

void ServiceMenuManager::date_edit(uint8_t &month,uint8_t &year)
 {
    	uint8_t loop=true;
    	uint8_t pos=0;

    	uint8_t temp_month=month;
		uint8_t temp_year=year;

    	uint8_t digit[4]={0,0,0,0};

    	print_time(temp_month,2, 0, 0, 7);
		COLON_ON();
		print_time(temp_year,2, 0, 0, 9);

//		 print_number(TCF_pressure[sel_GARM],3,0,0,1);
//		 print_string(7,"0000");

		digit[0]=temp_year%10;
		digit[1]=temp_year/10;

		digit[2]=temp_month%10;
		digit[3]=temp_month/10;
		beep(2);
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
				   print_time(temp_year,2, 0, 0, 9);
				   print_time(temp_month,2, 0, 0, 7);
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
    										 print_time(temp_year,2, 0, 0, 9);
    										 print_time(temp_month,2, 0, 0, 7);
    										 break;

    									//case 'd':
    									case VOL_DOWN_KEY:
    										if(pos)pos--;

    										print_string(7+(3-pos),"-");
    										beep(1);
    										while(KEY.value);
    										edit_blink_counter=0;
    										print_time(temp_year,2, 0, 0, 9);
    										print_time(temp_month,2, 0, 0, 7);
    										break;

    									case TIME_UP_KEY:
    									    if (pos < 2) // temp_year digits
    									    {
    									        if (digit[pos] < 9)
    									        {
    									        	 digit[pos]++;
    									        }
    									        else
    									        {
    									        	 digit[pos]=0;
    									        }
    									    }
    									    else // temp_month digits
    									    {
    									        if (pos == 2) // Units digit of temp_month
    									        {
    									            if (digit[3] == 1) // Tens = 1 → max units = 2
    									            {
    									                if (digit[2] < 2)
    									                    digit[2]++;
    									                else
    									                    digit[2] = 0;
    									            }
    									            else // Tens = 0 → max units = 9
    									            {
    									                if (digit[2] < 9)
    									                    digit[2]++;
    									                else
    									                    digit[2] = 0;
    									            }
    									        }
    									        else if (pos == 3) // Tens digit of temp_month
    									        {
    									            if (digit[3] < 1)
    									                digit[3]++;
    									            else
    									                digit[3] = 0;

    									            // After changing tens digit, adjust units digit if invalid
    									            if (digit[3] == 1 && digit[2] > 2)
    									                digit[2] = 0;
    									        }
    									    }

    									    temp_year = (digit[1] * 10) + digit[0];
    									    temp_month = (digit[3] * 10) + digit[2];
    									    beep(1);

    									    while (KEY.value);
    									    edit_blink_counter = 1001;
    									    break;

    									case TIME_DOWN_KEY:
    									    if (pos < 2) // temp_year digits
    									    {
    									        if (digit[pos] > 0)
    									        {
    									        	digit[pos]--;
    									        }
    									        else
    									        {
    									        	digit[pos]=9;
    									        }

    									    }
    									    else // temp_month digits
    									    {
    									        if (pos == 2) // Units digit of temp_month
    									        {
    									            if (digit[2] > 0)
    									                digit[2]--;
    									            else
    									            {
    									                if (digit[3] == 1)
    									                    digit[2] = 2;
    									                else
    									                    digit[2] = 9;
    									            }
    									        }
    									        else if (pos == 3) // Tens digit of temp_month
    									        {
    									            if (digit[3] > 0)
    									                digit[3]--;
    									            else
    									                digit[3] = 1;

    									            // After changing tens digit, adjust units digit if invalid
    									            if (digit[3] == 1 && digit[2] > 2)
    									                digit[2] = 2;
    									        }
    									    }

    									    temp_year = (digit[1] * 10) + digit[0];
    									    temp_month = (digit[3] * 10) + digit[2];
    									    beep(1);

    									    while (KEY.value);
    									    edit_blink_counter = 1001;
    									    break;


    									//case 'e':
    									case CLEAR_KEY:
    										beep(2);
    										 while(KEY.value);
    										break;
    									//case 'q':
    									case MUTE_KEY:
    										loop=0;
    										beep(1);
    										while(KEY.value);
    										break;

    									case START_STOP_KEY:
    									{
    										COLON_OFF();
    										print_string(7,"done");
    										beep(5);
    										delay_ms(500);

    										month=temp_month;
    										year=temp_year;

    										beep(1);
    										loop=0;
    									}
    									while(KEY.value);
    									break;
    								}
    	}
 }

void ServiceMenuManager::serial_number_edit(uint16_t &number)
        {
        	uint8_t loop=true;
        	uint8_t pos=0;

    		uint16_t temp_number=number;

        	uint8_t digit[4]={0,0,0,0};

        	print_time(temp_number,4, 0, 0, 7);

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

        										 while(KEY.value);
        										break;
        									//case 'q':
        									case MUTE_KEY:
        										loop=0;
        										beep(1);
        										while(KEY.value);
        										break;

        									case START_STOP_KEY:
        									{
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

uint16_t ServiceMenuManager::get_used_hours()
    {
    	last_saved_hour = EEPROM_dataread(EEPROM_last_saved_hour, 2);

    	total_used_hour = last_saved_hour;//last_saved_hour will be store in eeprom;

    	return total_used_hour;
    }

    // Function to handle "used hours" logic
 void ServiceMenuManager::load_used_hours(uint16_t current_used_minute)
    {

	    already_saved_min = EEPROM_dataread(EEPROM_already_saved_min, 1);
	    last_saved_hour = EEPROM_dataread(EEPROM_last_saved_hour, 2);

        already_saved_min += current_used_minute;                  // Accumulate minutes

        last_saved_hour += (already_saved_min / 60);               // Convert accumulated minutes to hours

        already_saved_min = (already_saved_min % 60);              // Only keep leftover minutes

        EEPROM_datawrite(EEPROM_last_saved_hour,last_saved_hour, 2);
        EEPROM_datawrite(EEPROM_already_saved_min,already_saved_min,1);
    }

    // ✅ MASTER FUNCTION: handles service menu interaction
 void ServiceMenuManager::run()
    {
        //char key;
        loop=true;
        //print_string(11," 1");
       // std::cout << "=== Service Menu Controller ===\n";
        factory_display_flag=true;
        service_Flag=true;
        read_service_datas_from_EEPROM();
        beep(1);
        currentOption=ServiceOption::UsageLockManager;

        while (loop)
        {

			power_status();
			if(!device_on_flag)break;

			myBattery.updateStatus();

			if(factory_display_flag)
			{
				factory_display_flag=false;

				displayMainSetting();
				displaySubSetting();
			}

           // std::cout << "\nPress key: [u]p  [d]own  [e]dit  [q]uit: ";
          //  std::cin >> key;

            switch (KEY.value)
						{
							//case 'u':
							case PRESS_DOWN_KEY:
								previousOption();
								factory_display_flag=true;
								beep(1);
								 while(KEY.value);
								break;
							//case 'd':
							case PRESS_UP_KEY:
								nextOption();
								factory_display_flag=true;
								beep(1);
								 while(KEY.value);
								break;
							//case 'e':
							case CLEAR_KEY:
								editSubSetting();
								factory_display_flag=true;
								 while(KEY.value);
								break;
							//case 'q':
							case MENU_KEY:
								//std::cout << "Exiting service menu.\n";
								loop=0;
								beep(1);
								 while(KEY.value);
								//return;
							//default:
							//	std::cout << "Invalid key! Use [u/d/e/q]\n";
								break;
						}
        }
        load_service_data_to_EEPROM();
        service_Flag=false;
    }

 void ServiceMenuManager::load_service_data_to_EEPROM()
 {
	 EEPROM_datawrite(EEPROM_last_saved_hour,last_saved_hour, 2);
	 EEPROM_datawrite(EEPROM_current_version,current_version, 2);
	 EEPROM_datawrite(EEPROM_mfd_Month,mfd_Month, 1);
	 EEPROM_datawrite(EEPROM_mfd_year,mfd_year, 1);
	 EEPROM_datawrite(EEPROM_serialNumber,serialNumber, 2);
	 EEPROM_datawrite(EEPROM_lsd_Month,lsd_Month, 1);
	 EEPROM_datawrite(EEPROM_lsd_year,lsd_year, 1);
 }

 void ServiceMenuManager::read_service_datas_from_EEPROM()
 {
	 last_saved_hour= EEPROM_dataread(EEPROM_last_saved_hour, 2);
	 current_version= EEPROM_dataread(EEPROM_current_version, 2);
	 mfd_Month      = EEPROM_dataread(EEPROM_mfd_Month, 1);
	 mfd_year= EEPROM_dataread(EEPROM_mfd_year, 1);
	 serialNumber= EEPROM_dataread(EEPROM_serialNumber, 2);
	 lsd_Month= EEPROM_dataread(EEPROM_lsd_Month, 1);
	 lsd_year= EEPROM_dataread(EEPROM_lsd_year, 1);
 }
