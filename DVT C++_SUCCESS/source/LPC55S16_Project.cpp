/*
 * Copyright 2016-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    LPC55S16_Project.cpp
 * @brief   Application entry point.
 */
#include "power_functions.h"
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "LPC55S16.h"
#include "fsl_debug_console.h"

#include "Driver_Timer.h"
#include "segment_header.h"
#include "Driver_ADC.h"
#include "Keypad.h"

#include"UART.h"
#include "vibration_sensor.h"
#include <math.h>
#include "STATE_LOOP.h"
#include "Inflation.h"
//#include "I2C_Driver.h"
#include "WF100D_Pressure_Sensor.h"
#include "alarm_functions.h"
#include "battery_24600.h"
#include  "sound.h"
#include "I2C_Driver.h"
#include "power_functions.h"
#include "menu_settings.h"
#include "Bootup.h"

#include "Service_Settings.h"
#include "UsageHoursLock.h"



//#include "driver_RTC.h"
#include "IO_EXPANDER_TCA9535.h"
#include "EXTERNAL_RTC.h"
/*hxt 26-04-2025*/
/* TODO: insert other include files here. */

/* TODO: insert other definitions and declarations here. */

/*
 * @brief   Application entry point.
 */
extern void state_loop();

void delay();
uint8_t read_dly;

//uint8_t vol_lvl[6]={0,1,3,7,15,31};


extern void peripheral_init(void);

uint32_t LED_buff[50];
uint32_t LED_buff1[4];


uint32_t LED_ULN[50];

uint16_t disp_LSB[10];
uint16_t disp_MSB[10];



extern void init_hx710b();
extern uint32_t read_data();
extern void Timer0_Init();


extern void DRV_8411_on();
extern void DRV_8411_off();


extern void solei_config(void);
extern uint8_t sol_arr[30];

extern char full_str[40];
extern volatile int data_received;
extern void cake_checking();
 void delay2();


 extern void akas_intro();
 extern void power_off_screen();
 extern uint64_t Strain_Data_Read(void);
 extern float convertToMMHg(long raw);
 extern uint16_t Pressure_ADC(void);
 extern float adc_to_mmhg(long adc_value, long previous_adc);
 long previous_adc;
 extern uint16_t BZ_lvl;

 extern void off_full_screen();


 /* ALL APPLICATION RUNSTATE ,STOP STATE & POWER FUNCTION ALL COMPLETED*/
 /* EEPROM VERIFIED */



uint16_t dummy_counter=0;

uint8_t dutycycle_on=0;
//extern void calibrate_zero_psi(float current_pressure);
extern void test_adc();

uint8_t full_period;
uint8_t dynamic_on;

uint8_t cake_off=0;
extern void print_string(char pos,const  char *s);
/*KEYPAD SUCESS CODE 17-06-2025*/
/*PRESSURE SENSOR  SUCcESS CODE 17-06-2025*/
/*solenoid driver  SUCcESS CODE 17-06-2025*/
/*buzzer / vibration/ power adc SUCcESS CODE 17-06-2025*/


uint16_t adcToVoltage(uint16_t adcValue)
{
	uint16_t temp=0;

	temp = (uint16_t)((((float)adcValue / 4095.0) * 3.3)*100.0);
    return temp;
}
extern void allglow_disp();
extern uint16_t store_val;
extern void speaker_run(void);
extern float adcToMotorVoltage(uint16_t adc_value);
extern void self_test();
void testing();
int main(void)
{
//	uint16_t screen_adc = 0;
//	uint16_t temp=1;
	//uint32_t Result_ADC_value = 0;
	/* set BOD VBAT level to 1.65V */
	POWER_SetBodVbatLevel(kPOWER_BodVbatLevel1650mv, kPOWER_BodHystLevel50mv, false);
	POWER_DisablePD(kPDRUNCFG_PD_LDOGPADC);
	// BOARD_InitBootPins();
	SystemCoreClockUpdate();

	peripheral_init();

	default_values_update();
	boot_up();
	off_full_screen();
	device_on_flag=0;
	store_val=5435;
	WF_100D_press.edited_pressure[1]=100;
	WF_100D_press.calib_mmhg_adc[0]=1971;
	WF_100D_press.calib_mmhg_adc[1]=2410;//2433;

    // testing();
	while(1)
	{
		   power_status();
		   //if(!device_on_flag)break;
		   myBattery.updateStatus();

		   if(device_on_flag)
		   {
			   device_on_flag = alarm.bootup();

			   if(device_on_flag)home.home_settings();

			   if(device_on_flag)Runtime.Tasks();
		   }
	}
 return 0;
}
void testing()
{
	uint16_t temp=1;
	uint16_t motor_is_on=0;

//	EEPROM_datawrite(EEPROM_default_garment,123, 1);


	MOTOR_VOLTAGE_MAX(); //9.54 v  2.581v adc // 9.27v  2.504
	// MOTOR_VOLTAGE_MED(); //8.57 v  2.318v adc // 8.34v  2.252
	//MOTOR_VOLTAGE_MIN(); //7.6 v  2.058v adc // 7.40 1.999

	LOAD_SW_ENABLE();
	//LOAD_SW_DISABLE();
	CONFIG_TCA9535();
	 DRV_8411_on();
    while(1)
    {

    }

	sol_arr[0] = 1;
	sol_arr[1] = 1;
	sol_arr[2] = 1;
	////
//	sol_arr[3] = 1;
//	sol_arr[4] = 1;
//	sol_arr[5] = 1;
//	DRV_8411_on();
//
	solei_config();
//
	LOAD_SW_ENABLE();
	//LOAD_SW_DISABLE();
    CONFIG_TCA9535();
//    DRV_8411_on();
	while(1)
	{

		DRV_8411_on();
		sol_arr[0] = 1;
		solei_config();
		 delay_ms(3500);

		sol_arr[1] = 1;
		solei_config();
		 delay_ms(3000);

		sol_arr[2] = 1;
		solei_config();
		 delay_ms(3000);

		 DRV_8411_off();
		sol_arr[0] = 0;
		sol_arr[1] = 0;
		sol_arr[2] = 0;
		solei_config();

		 delay_ms(4000);
//		if (!motor_is_on && temp <= (60)/*PRESSURE_ON_THRESHOLD*/)
//		        {
//		        	LOAD_SW_ENABLE();
//		        	CONFIG_TCA9535();
//		            DRV_8411_on();
//		            print_string(4, "on ");
//		            motor_is_on = true;
//		        }
//		        else if (motor_is_on && temp > (60)/*PRESSURE_OFF_THRESHOLD*/)
//		        {
//		        	print_string(4, "off");
//					LOAD_SW_DISABLE();
//					CONFIG_TCA9535();
//		            DRV_8411_off();
//		            motor_is_on = false;
//		        }
//
//				temp = read_smoothed_pressure();
//				print_time(temp,3,0,0,1);
	}
}
void delay()
{
	uint32_t count;
	for(count=0;count<20000;count++)
	{

	}
}

void delay2()
{
	uint32_t count;
	for(count=0;count<20000;count++)
	{

	}
}
//speaker_run();

//    	 EEPROM_datawrite(0x98,258,2);
//    	 screen_adc = EEPROM_dataread(0x98,2);
//    	 print_time(screen_adc,4,0,0,7);
//	 	print_time(KEY.value,10,0,0,1);



	//DRV_8411_off();

//	MOTOR_VOLTAGE_MAX(); //9.54 v  2.581v adc // 9.27v  2.504
//	// MOTOR_VOLTAGE_MED(); //8.57 v  2.318v adc // 8.34v  2.252
//	//MOTOR_VOLTAGE_MIN(); //7.6 v  2.058v adc // 7.40 1.999
//
//	LOAD_SW_ENABLE();
//	CONFIG_TCA9535();


//	sol_arr[0] = 1;
//	sol_arr[1] = 1;
//
////sol_arr[2] = 1;
//////
////sol_arr[3] = 1;
////sol_arr[4] = 1;
//sol_arr[5] = 1;
//DRV_8411_on();
//
//solei_config();
////
//	device_on_flag=1;
////	//alarm.bootup();
//   DRV_8411_on();
////	DRV_8411_off();
//	LOAD_SW_ENABLE();
//	MOTOR_VOLTAGE_MAX();
//	solei_config();
//	CONFIG_TCA9535();
//
//	 while(1)
//	 {
//		 screen_adc = ADC_read(ADC_CH_PLUNGER_POT);
//		 screen_adc = (uint16_t)(adcToMotorVoltage(screen_adc)*10);
//		 print_time((screen_adc),2,0,0,11);
//
//		 screen_adc = Pressure_ADC();
//		 print_time(screen_adc,4,0,0,1);
//
//		 screen_adc = read_smoothed_pressure();
//		 print_time(screen_adc,4,0,0,7);
//
//		 while(KEY.value);
//	 }

//	 EEPROM_datawrite(0x98,159,2);
//	 screen_adc = EEPROM_dataread(0x98,2);
//	 print_time(screen_adc,4,0,0,7);

//	  now.setRTCDateTime(29, 3, 2025,
//				  23, 59, 50);
//
//
//*/
//
//	sol_arr[0] = 1;
//	sol_arr[1] = 0;
//	solei_config();
//	DRV_8411_on();
//	// DRV_8411_off();
//	 LOAD_SW_ENABLE();
//	CONFIG_TCA9535();
//
//	uint16_t  SET_PRESSURE=60;
//
//	while(1)
//	{
//		temp = read_smoothed_pressure();
//		 print_time(temp,4,0,0,1);
//
//		 if(temp>(SET_PRESSURE+20))
//		 {
////			 LOAD_SW_DISABLE();
////			 CONFIG_TCA9535();
//			 DRV_8411_off();
//		 }
//		 else if(temp<(SET_PRESSURE-5))
//		 {
////			 LOAD_SW_ENABLE();
////			 CONFIG_TCA9535();
//			 DRV_8411_on();
//		 }
//
//	}
//	BATT_CE_EN
//	  while(1)
//	  {
//		  now.getRTCDateTime(rtcDateTime);
//
//		  print_time(rtcDateTime.day,2,0,0,7);
//		  print_time(rtcDateTime.month,2,0,0,9);
//		  print_time(rtcDateTime.year%100,2,0,0,11);
//
//		  print_time(rtcDateTime.hour,2,0,0,1);
//		  print_time(rtcDateTime.minute,2,0,0,3);
//		  print_time(rtcDateTime.second,2,0,0,5);
//		  delay_ms(200);
//
////		  screen_adc=ADC_read(ADC_CH_PLUNGER_POT);
////
////
////		  print_time((adcToMotorVoltage(screen_adc)*100),6,0,0,1);
////		  delay_ms(200);
//		//  LPADC_Init(ADC_CH_PLUNGER_POT);
//	  }
//	  LOAD_SW_ENABLE();
//	  DRV_8411_on();
//IOCON->PIO[1][6]=0X100;                            //[DIGITMODE=1]
//	 GPIO->DIR[1]|=1<<6;
//	 GPIO->CLR[1]|=1<<6;

//	buzzer_pwm();
//// pwm_sta(45000,sound_level[6]);

//while(1)
//{
//	//beep(1);
//	// alarm_sound_tone();
//	// beep_sound();
//	// long_beep_sound();
//	// Power_off_beep_sound();
//	// delay_ms(2000);
//}


//sol_arr[0] = 1;
//sol_arr[1] = 1;
//sol_arr[2] = 1;
////
//sol_arr[3] = 1;
//sol_arr[4] = 1;
//sol_arr[5] = 1;
//DRV_8411_on();
//solei_config();
//i2c_Init_2(I2C_SPEED_100_2);
//
//EEPROM_datawrite(0x67,61534,2);
//
//
//ADC_value = EEPROM_dataread(0x98,2);
//
//batt_pin_init();
//
//
//GPIO->CLR[1]|=(1<<1);
//
//while(1)
//{
//
//	ADC_value=ADC_read(BAT_SENSE_ADC);
//			print_time(ADC_value,4,0,0,7);
//
//			batt_stat();
//			battery_status();
//
//	print_time(GPIO->B[1][26],1,0,0,11); // stat
//	print_time(GPIO->B[1][27],1,0,0,12); // pg
//
//	print_time(G_Battery_err_ver,2,0,0,1);
//
//}

//cake_off=0;
//	BATT_CE_EN
//	print_time(1,1,0,0,3);
//	while(1)
//	{
//
//			ADC_value=ADC_read(BAT_SENSE_ADC);
//
//			print_time(adcToVoltage(ADC_value),3,0,0,4);
//
//					print_time(ADC_value,4,0,0,7);
//
//					batt_stat();
//					battery_status();
//
//			print_time(GPIO->B[1][26],1,0,0,11); // stat
//			print_time(GPIO->B[1][27],1,0,0,12); // pg
//
//			//print_time(G_Battery_err_ver,2,0,0,1);
//
//			delay_ms(200);
//
//			if(KEY.value==START_STOP_KEY)
//			{
//
//				if(cake_off)
//				{
//					cake_off=0;
//					BATT_CE_EN
//					print_time(1,1,0,0,3);
//				}
//				else
//				{
//					cake_off=1;
//					BATT_CE_DIS
//					print_time(0,1,0,0,3);
//				}
//
//
//				while(KEY.value);
//			}
//
//	}




