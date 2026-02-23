/*
 * battery_24600.h
 *
 *  Created on: 24-May-2025
 *      Author: Software4
 */
#include "Driver_ADC.h"

#define  BATT_STAT		    ((GPIO->PIN[1] & 1<<26)==1<<26)
#define  BATT_PG			((GPIO->PIN[1] & 1<<27)==1<<27)

#define  BATT_CE_EN		     GPIO->SET[1]|=(1<<1);
#define  BATT_CE_DIS		 GPIO->CLR[1]|=(1<<1);

#define  BATT_CE_READ		 ((GPIO->PIN[1] & 1<<1)==1<<1)

//#define  MAINS_PIN_READ      ((GPIO->PIN[1] & 1<<9)==1<<9)
#define  MAINS_PIN_READ      ((GPIO->PIN[0] & 1<<24)==1<<24)

#define BATTERY_CRITICAL 	2368.0
#define BATTERY_FULL	 	2990.0

 class ADC_sampling
 {
	public :
	//functions
	uint16_t ADC_bat_status(uint16_t Raw_val, uint16_t Data_diff,uint8_t samples);

	private:

	//counters
	uint8_t  count=0;
	uint8_t  current_pos=0;
	uint16_t Sample_data=0;

	//data
	uint16_t Raw_data[20];
	uint32_t total_average=0;

	//flags
	bool  Err_flag=false;
	bool  Fail_count=false;

 };

 extern ADC_sampling sampled;

class battery
{
  public:
			//functions
			void initialization(void);
			void updatePowerSource(void);
			void updateStatus(void);
			uint8_t checkError(void);

			//counters
			uint8_t BLINK;
			uint16_t errorTransitionCount=0;

			//data
			uint8_t percent;
			uint8_t per_hours;
			//flags
			bool home_flag=false;
			bool self_test=false;
			bool bat_err_flag=false;
			//functions
						void showBatteryLevel(uint8_t level);
						void showChargingAnimation(uint8_t level);
						uint16_t smooth_percentage(float raw);

  private:


			//counters
			uint8_t pow_switch_cnt=0;
			uint8_t err_count=0;

			//data
			uint8_t Prev_value;
			uint8_t level;
			uint16_t temp_bat_ADC=0;
			float battery_avg=0;
			float perc_val=0.0;
			float range=(BATTERY_FULL - BATTERY_CRITICAL);
			float filtered;
			float alpha =0.01; // smoothing factor between 0 (smooth) and 1 (fast)

			//flags
			bool BT_mode=false;
			bool BT_full=false;
			bool prev_main_flag=true;
			bool mains_bat_swt_flag=false;
			bool STAT_pin=false;
			bool full=false;
};

extern battery myBattery;



