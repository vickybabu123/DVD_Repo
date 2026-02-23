/*
 * menu_settings.cpp
 *
 *  Created on: 10-Jul-2025
 *      Author: Software4
 */
#include "menu_settings.h"
#include "Keypad.h"
#include "segment_header.h"
#include  "sound.h"
#include "Driver_Timer.h"
#include "I2C_Driver.h"
#include "power_functions.h"
#include "battery_24600.h"
#include "UsageHoursLock.h"
Menu_Setting my_Menu;

void Menu_Setting::func()
{
	// UsageLockManager lockMgr;

    void (Menu_Setting::*menuObj[MENU_TOTAL])()=
                            {
								&Menu_Setting::default_gram_disp,
								&Menu_Setting::single_garment_mode,
								&Menu_Setting::intervel_time,
								&Menu_Setting::smart_mode,
								&Menu_Setting::battery_indication,
								&Menu_Setting::defult_time_disp,
								&Menu_Setting::charging_mode_disp,
								&Menu_Setting::dafult_therapytime_disp,
								&Menu_Setting::standbymode_display,
								&Menu_Setting::nibp_Disp,
								&Menu_Setting::rental_disp
								//&UsageLockManager:: run
                            };

    initialization();



	while(loop)
	{
		 power_status();
		 if(!device_on_flag)break;
		 myBattery.updateStatus();

             if(main_scroll<MENU_TOTAL )
             {
            	 (my_Menu.*menuObj[main_scroll])();
             }

			 handle_keys();

	}
    menu_Flag=false;
	update_selection();
}

void Menu_Setting::initialization()
{
	loadFromEEPROM();
	menu_Flag=true;
	loop=true;
	update_flag=true;
	main_menu_display_flag=true;
	main_scroll=0;
	selected_option = last_selected_sub_option[main_scroll];
	beep(5);
}
void Menu_Setting::handle_keys()
{
switch(KEY.value)
					{
					  case MENU_KEY:
					  {
						  loop=false;
						  beep(5);
						  while(KEY.value);
					  }
					  break;


					  case START_STOP_KEY:
					  		  {
					  			update_flag=true;
					  			main_menu_display_flag=true;
					  			last_selected_sub_option[main_scroll]=selected_option ;

					  			if (main_scroll != default_garment  && main_scroll != default_time_display  && main_scroll != default_target_time && main_scroll != nibp_measure)
					  			{
									COLON_OFF();
									SECS_OFF();
									MIN_OFF();
					  			}
                                if(main_scroll == single_garm_mode)
                                {
                                	SLASH_ON();
                                }
                                if(main_scroll != UsageLockManager_s)print_string(7,"done");
					  			 beep(5);delay_ms(100);
			                     while(KEY.value);
			                     print_string(7,"    ");
					  		  }

					  		  break;
					  case THIGH_KEY:
					  		  		  {
					  		  			if(main_scroll == default_garment)
					  		  			{
											update_flag=true;
											selected_option=1;
											beep(1);
					  		  			}
					  		  			else
					  		  			{
											beep(5);
											delay_ms(100);
											beep(5);
											delay_ms(100);
					  		  			}

					  		  			while(KEY.value);
					  		  		  }
					  		  		  break;
					  case CALF_KEY:
					                 {
					                	 if(main_scroll == default_garment)
					                	 {
											 selected_option=2;

											 update_flag=true;
											 beep(1);
					                	 }
					                	 else
					                	 {
											beep(5);
											delay_ms(100);
											beep(5);
											delay_ms(100);
					                	 }
											while(KEY.value);
					  		  		  }
					  		  		  break;
					  case FOOT_KEY:
					  	  	  	  	  {
										if(main_scroll == default_garment)
										{
											 selected_option=3;

											 update_flag=true;


											beep(1);
										}
										else
										{
											beep(5);
											delay_ms(100);
											beep(5);
											delay_ms(100);
										}
										while(KEY.value);
									  }
					  		  		  break;
					  case PRESS_UP_KEY:
					  		  		  {
					  		  			update_flag=true;
					  		  			main_menu_display_flag=true;

					  		  		     main_scroll++;
					  		  			if(main_scroll>=MENU_TOTAL )main_scroll=0;

					  		  		    selected_option =last_selected_sub_option[main_scroll];

					  		  		    beep(1);
					  		  		    while(KEY.value);
					  		  		  }

					  		  		  break;
					  case PRESS_DOWN_KEY:
					  		  		  {
					  		  			update_flag=true;
					  		  			main_menu_display_flag=true;

					  		  			if(main_scroll)main_scroll--;
					  		  			else main_scroll=(MENU_TOTAL -1);

					  		  		    selected_option =last_selected_sub_option[main_scroll];

					  		  			beep(1);
					  		  		    while(KEY.value);
					  		  		  }
					  		  		  break;
					  case TIME_UP_KEY:
					  		  		  {
					  		  			  if(main_scroll!=default_garment && main_scroll!=nibp_measure)
											{
												update_flag=true;

												selected_option ++;
												if(selected_option  >= sub_OPT_LIM[main_scroll])selected_option =0;

												beep(1);
											}
											else
												{
													beep(5);
													delay_ms(100);
													beep(5);
													delay_ms(100);
												}

					  		  		     while(KEY.value);
					  		  		  }
					  		  		  break;
					  case TIME_DOWN_KEY:
					  		  		  {
											if(main_scroll!=default_garment && main_scroll!=nibp_measure)
											{
												update_flag=true;

												if(selected_option )selected_option --;
												else selected_option =(sub_OPT_LIM[main_scroll]-1);
												beep(1);
											}
											else
												{
													beep(5);
													delay_ms(100);
													beep(5);
													delay_ms(100);
												}
					  		  		  }

					  		  		    while(KEY.value);

					  		  		  break;
					  case MUTE_KEY:
					  		  		  {
//										loop=0;
//										while(KEY.value);
					  		  		  }
					  		  		  break;
					  case VOL_UP_KEY:
					  		  		  {

					  		  		  }
					  		  		  break;
					  case VOL_DOWN_KEY:
									  {


									  }

									  break;
					  case CLEAR_KEY:
					                {


					                	//while(KEY.value);
					                }
									  break;


					}
}

void Menu_Setting::default_gram_disp()
{
	   if(update_flag)
	   {
		   update_flag=false;


		if(main_menu_display_flag)
		{
			main_menu_display_flag=false;
			PRESSURE_OFF();
			REMAIN_OFF();
			SLASH_OFF();
			SYS_OFF();
			DIA_OFF();
			HOUR_OFF();
			MIN_OFF();
			TIME_OFF();
			LEG_OUTLINE_ON();
			print_string(11," 1");
			SLASH_ON();
			print_string(1,"deF");
			print_string(4,"gAr");

		}

		if(selected_option==1)
		{

			FOOT_WHITE_OFF();
			THIGH_RED_OFF();
			THIGH_WHITE_ON();
			CALF_WHITE_ON();

			print_string(7,"tIGH");
		}
		else if(selected_option==2)
		{
			THIGH_WHITE_OFF();
			//FOOT_RED_OFF();
			FOOT_WHITE_OFF();
			CALF_WHITE_ON();
			print_string(7,"CALf");
		}
		else if(selected_option==3)
		{
			THIGH_WHITE_OFF();
			CALF_WHITE_OFF();
			FOOT_WHITE_ON();
			print_string(7,"FOOt");
		}
		else
		{
			CALF_WHITE_OFF();
			FOOT_WHITE_OFF();
			THIGH_WHITE_OFF();
			print_string(7,"    ");
		}
	   }
}

void Menu_Setting::single_garment_mode()
{
	if(update_flag)
		   {
				   update_flag=false;

				if(main_menu_display_flag)
				{
					main_menu_display_flag=false;
					LEG_OUTLINE_OFF();
					CALF_WHITE_OFF();
					THIGH_WHITE_OFF();
					FOOT_WHITE_OFF();

					SECS_OFF();

					print_string(11," 2");
					SLASH_ON();
					print_string(1,"onegar");

				}

				if(selected_option==2)
				{
					print_string(7,"L on");
				}
				else if(selected_option==1)
				{
					print_string(7,"R on");
				}
				else
				{
					print_string(7," OFF");
				}

		   }
}

void Menu_Setting::intervel_time()
{
	if(update_flag)
		   {
				   update_flag=false;

				if(main_menu_display_flag)
				{
					main_menu_display_flag=false;
					LEG_OUTLINE_OFF();
					SLASH_OFF();
					SECS_ON();
					print_string(11," 3");

					print_string(1,"  reSt");
				}

				if(selected_option==0)print_string(7,"  12");
				if(selected_option==1)print_string(7,"  24");
				if(selected_option==2)print_string(7,"  36");
				if(selected_option==3)print_string(7,"  48");
				if(selected_option==4)print_string(7,"  60");
		   }
}

void Menu_Setting::battery_indication()
{
	if(update_flag)
		   {
				   update_flag=false;

				if(main_menu_display_flag)
				{
					main_menu_display_flag=false;
					LEG_OUTLINE_OFF();
					CALF_WHITE_OFF();
					THIGH_WHITE_OFF();
					FOOT_WHITE_OFF();
					MIN_OFF();
					SECS_OFF();
					ELAPSED_OFF();
					REMAIN_OFF();

					print_string(11," 5");
					SLASH_OFF();
					print_string(1,"bAttry");

				}

				if(selected_option )
				{
					print_string(7,"per ");
				}
				else
				{
					print_string(7,"HOur");
				}

		   }
}

void Menu_Setting::defult_time_disp()
{
	if(update_flag)
		   {
				   update_flag=false;

				if(main_menu_display_flag)
				{
					main_menu_display_flag=false;


					print_string(11," 6");
					SLASH_ON();
					print_string(1,"  ddis");
					print_string(7,"    ");

				}

				if(!selected_option )
				{
					print_string(7,"    ");
					REMAIN_OFF();
					HH_MIN_OFF();
					SECS_OFF();

					ELAPSED_ON();						 						                           // Hide seconds
					HOUR_ON();
					MIN_ON();
					TIME_ON();
				}
				else if(selected_option==1)
				{
					print_string(7,"    ");
					ELAPSED_OFF();

					REMAIN_ON();
					HOUR_ON();
					MIN_ON();
					TIME_ON();
				}
				else if(selected_option==2)
				{
					REMAIN_OFF();
					ELAPSED_OFF();

					HOUR_OFF();
					MIN_OFF();
					TIME_OFF();
					HH_MIN_OFF();
					SECS_OFF();

					SLASH_ON();
					print_string(7,"both");
				}

		   }
}

void Menu_Setting::charging_mode_disp()
{
	if(update_flag)
		   {
				   update_flag=false;

				if(main_menu_display_flag)
				{
					main_menu_display_flag=false;
					COLON_OFF();
					MIN_OFF();
					ELAPSED_OFF();
					TARGET_OFF();
					REMAIN_OFF();

					print_string(11," 7");
					SLASH_OFF();
					print_string(1,"CHArgE");
				}

				if(!selected_option )
				{
					print_string(7,"dFLt");
				}
				else
				{
					print_string(7,"faSt");
				}

		   }
}

void Menu_Setting::dafult_therapytime_disp()
{
	if(update_flag)
			   {
					   update_flag=false;

					if(main_menu_display_flag)
					{
						main_menu_display_flag=false;

						STANDBY_OFF();
						HH_MIN_OFF();
						COLON_OFF();
						SECS_OFF();
						print_string(11," 8");
						SLASH_ON();
						print_string(1,"  dtAr");
						//print_string(7,"0000");

						HOUR_ON();
						MIN_ON();
						TIME_ON();
						TARGET_ON();
						COLON_ON();

						total_minutes=last_selected_sub_option[main_scroll];

						hour = total_minutes / 60;
						mins = total_minutes % 60;



						print_time(hour,2, 0, 0, 7);
						print_time(mins,2, 0, 0, 9);

						edit_loop=1;
					}

					while(edit_loop)
					{

						if(main_menu_display_flag)
						{
							main_menu_display_flag=false;

							STANDBY_OFF();
							HH_MIN_OFF();
							COLON_OFF();
							SECS_OFF();
							print_string(11," 7");
							SLASH_ON();
							print_string(1,"  dtAr");
							//print_string(7,"0000");

							HOUR_ON();
							MIN_ON();
							TIME_ON();
							TARGET_ON();
							COLON_ON();

							total_minutes=last_selected_sub_option[main_scroll];

							hour = total_minutes / 60;
							mins = total_minutes % 60;



							print_time(hour,2, 0, 0, 7);
							print_time(mins,2, 0, 0, 9);

							//edit_loop=1;
						}

						power_status();
						myBattery.updateStatus();

						def_ThrepyHandle_keys();

					}



			   }
}

void Menu_Setting::standbymode_display()
{
	if(update_flag)
			   {
					   update_flag=false;

					if(main_menu_display_flag)
					{
						main_menu_display_flag=false;
						PRESSURE_OFF();
						SLASH_OFF();
						SYS_OFF();
						DIA_OFF();
						MIN_OFF();
						TIME_OFF();
						HOUR_OFF();
						COLON_OFF();
						SLASH_OFF();
						TARGET_OFF();

						print_string(11," 9");

						print_string(1,"stnDBy");
						STANDBY_ON();

					}

					if(!selected_option )
					{

						HH_MIN_OFF();
						COLON_OFF();
						SECS_OFF();
						print_string(7," OFF");
					}
					else if(selected_option ==1)
					{

						HH_MIN_ON();
						COLON_ON();

						SECS_ON();

						print_time(0002,4, 0, 0, 7);
					}
					else if(selected_option ==2)
					{
						HH_MIN_ON();
						COLON_ON();

						SECS_ON();

						print_time(0005,4, 0, 0, 7);
					}


			   }
}
void Menu_Setting::nibp_Disp()
{
	if(update_flag)
			   {
					   update_flag=false;

					if(main_menu_display_flag)
					{
						main_menu_display_flag=false;
						REMAIN_OFF();
						HH_MIN_OFF();
						COLON_OFF();
						SECS_OFF();
						LEG_OUTLINE_OFF();
						THIGH_WHITE_OFF();
						FOOT_WHITE_OFF();
						CALF_WHITE_OFF();

						HH_MIN_OFF();
						STANDBY_OFF();
						HOUR_OFF();
						MIN_OFF();
						TIME_OFF();
						TARGET_OFF();
						COLON_OFF();
						SECS_OFF();

						PRESSURE_ON();
						print_string(11,"10");
						SLASH_ON();
						SYS_ON();
						DIA_ON();
						print_string(1," -  - ");
						print_string(7,"nIbp");

					}

			   }
}

void Menu_Setting::smart_mode()
{
	if(update_flag)
			   {
					   update_flag=false;

					if(main_menu_display_flag)
					{
						main_menu_display_flag=false;
						LEG_OUTLINE_ON();
						CALF_WHITE_OFF();
						THIGH_WHITE_OFF();
						FOOT_WHITE_OFF();
						 REMAIN_OFF();

						SECS_OFF();

						print_string(11," 4");
						SLASH_OFF();
						print_string(1,"detect");

					}

					if(selected_option )
					{
						print_string(7,"  on");
					}
					else
					{
						print_string(7," OFF");
					}

			   }
}
void Menu_Setting::rental_disp()
{
	if(update_flag)
	{

		PRESSURE_OFF();
		SLASH_OFF();
		SYS_OFF();
		DIA_OFF();

		update_flag=false;
		print_string(11,"11");
	    lockMgr.showUsage_days();
	}
}
void Menu_Setting::update_selection()
{
	EEPROM_datawrite(EEPROM_default_garment,last_selected_sub_option[default_garment], 1);
	EEPROM_datawrite(EEPROM_single_garm_mode,last_selected_sub_option[single_garm_mode], 1);
	EEPROM_datawrite(EEPROM_interval_time,last_selected_sub_option[interval_time], 1);
	EEPROM_datawrite(EEPROM_SMART_MODE,last_selected_sub_option[SMART_MODE], 1);
	EEPROM_datawrite(EEPROM_battery_Indication,last_selected_sub_option[battery_Indication], 1);
	EEPROM_datawrite(EEPROM_default_time_display,last_selected_sub_option[default_time_display], 1);
	EEPROM_datawrite(EEPROM_charge_mode,last_selected_sub_option[charge_mode], 1);
	EEPROM_datawrite(EEPROM_default_target_time,last_selected_sub_option[default_target_time], 2);
	EEPROM_datawrite(EEPROM_standby_mode,last_selected_sub_option[standby_mode], 1);
	EEPROM_datawrite(EEPROM_nibp_measure,last_selected_sub_option[nibp_measure], 1);
}

void Menu_Setting::loadFromEEPROM()
{
	last_selected_sub_option[default_garment]       = EEPROM_dataread(EEPROM_default_garment, 1);
	last_selected_sub_option[single_garm_mode]      = EEPROM_dataread(EEPROM_single_garm_mode, 1);
	last_selected_sub_option[interval_time]         = EEPROM_dataread(EEPROM_interval_time, 1);
	last_selected_sub_option[SMART_MODE]            = EEPROM_dataread(EEPROM_SMART_MODE, 1);
	last_selected_sub_option[battery_Indication]    = EEPROM_dataread(EEPROM_battery_Indication, 1);
	last_selected_sub_option[default_time_display]  = EEPROM_dataread(EEPROM_default_time_display, 1);
	last_selected_sub_option[charge_mode]           = EEPROM_dataread(EEPROM_charge_mode, 1);
	last_selected_sub_option[default_target_time]   = EEPROM_dataread(EEPROM_default_target_time, 2);
	last_selected_sub_option[standby_mode]          = EEPROM_dataread(EEPROM_standby_mode, 1);
	last_selected_sub_option[nibp_measure]          = EEPROM_dataread(EEPROM_nibp_measure, 1);
}

void Menu_Setting::def_ThrepyHandle_keys()
{
	switch(KEY.value)
	{
			case MENU_KEY:
							{

								 loop=false;
								 edit_loop=false;

								beep(5);
								while(KEY.value);

								break;
							}
			case PRESS_UP_KEY:
							  {
								update_flag=true;
								main_menu_display_flag=true;

								 main_scroll++;
								if(main_scroll>=MENU_TOTAL )main_scroll=0;

								selected_option =last_selected_sub_option[main_scroll];
								edit_loop=false;
								beep(1);
								while(KEY.value);
							  }

							  	  	  break;

			case PRESS_DOWN_KEY:
								  {
									update_flag=true;
									main_menu_display_flag=true;

									if(main_scroll)main_scroll--;
									else main_scroll=(MENU_TOTAL -1);

									selected_option =last_selected_sub_option[main_scroll];
									edit_loop=false;
									beep(1);
									while(KEY.value);
								  }
								  	  break;

			case TIME_UP_KEY:
						  {
							     if(total_minutes<=HOURS_99)
							     {
							    	 total_minutes += 30;
							     }
							     if(total_minutes>=HOURS_99)
							     {
							    	 total_minutes=HOURS_99;
							     }
							     hour = total_minutes / 60;
							     mins = total_minutes % 60;



								print_time(hour,2, 0, 0, 7);
								print_time(mins,2, 0, 0, 9);

								beep(1);
								while(KEY.value);
						  }
						  break;
			case TIME_DOWN_KEY:
						  {


							  if(total_minutes>=30)
								 {
									 total_minutes -= 30;
								 }

								if(total_minutes < 30)
								{
								    total_minutes=0;
								}

								 hour = total_minutes / 60;
								 mins = total_minutes % 60;



								print_time(hour,2, 0, 0, 7);
								print_time(mins,2, 0, 0, 9);

							beep(1);
							while(KEY.value);
						  }
						  break;
			case START_STOP_KEY:
						  {
							last_selected_sub_option[default_target_time]=total_minutes ;


							main_menu_display_flag=true;


							print_string(7,"done");
							COLON_ON();
							beep(5);delay_ms(100);
							while(KEY.value);
							print_string(7,"    ");
						  }
						  break;
			case VOL_UP_KEY:
						  {

						  }

						  break;
			case VOL_DOWN_KEY:
						  {


						  }
						  break;


						  }
}
