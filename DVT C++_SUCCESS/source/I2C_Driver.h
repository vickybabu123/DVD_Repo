#ifndef DRIVER_I2C_H_
#define DRIVER_I2C_H_
#include <stdio.h>
#include "stdint.h"
//#include "Header.h"

//#ifndef NULL
//#define NULL 0
//#endif

//#define I2SCHL 75
//#define I2SCLL 75
//
//#define I2C_PINSEL            LPC_PINCON->PINSEL1
//
//#define I2C_FUNCMASK          0X03C00000
//#define I2C_FUNCBIT           0X01400000
//
////    24c512 SETTINGS   //
//
//#define M24C512_ADDR        0
//#define DATA_ADDR           0
////
////    I2C CONTROL CLEAR FLAG    //
//
//#define I2C_FLAG_AAC         (1<<2)
//#define I2C_FLAG_SIC         (1<<3)
//#define I2C_FLAG_STAC        (1<<5)
//#define I2_FLAGC_I2ENC       (1<<6)
//
////    I2C CONTROL SET FLAG    //
//
//#define  I2C_FLAG_AA        (1<<2)
//#define  I2C_FLAG_SI        (1<<3)
//#define  I2C_FLAG_STO       (1<<4)
//#define  I2C_FLAG_STA       (1<<5)
//#define  I2C_FLAG_I2EN      (1<<6)

extern uint8_t slave_add;

#define	FLEXCOMM_INDEX_2	    1
#define I2C_SLAVE_ADD_2		0xA8          //0xA8 // 0x54
#define WRITE_BIT_2			0x00
#define READ_BIT_2			0x01
//---- I2C Speed
#define  I2C_SPEED_100_2   0
#define  I2C_SPEED_400_2   1

//--- Errors

#define  I2C_NO_ERR                    0
#define  I2C_ERR_NO_RESPONSE           1
#define  I2C_ERR_WRONG_PARAM           2
#define  I2C_ERR_24XX_WR_TIMEOUT       3
#define  I2C_ERR_24XX_BAD_ADDR         4
#define  I2C_ERR_24XX_BAD_TYPE         5
#define  I2C_ERR_24XX_BAD_PAGESIZE     6
#define  I2C_ERR_24XX_WRONG_NUM        7
#define  I2C_ERR_LM75_WRONG_REGISTER   8
#define  SLAVE_ADDRESS_EEPROM    0XA8        //EEPROM new address changed A2,A1,A0-> 1,0,0.
                                                   //New mother boart correction.


//--- EEPROM 24xx write timeout ( > 5 mS)

//#define  I2C_WR_24XX_TIMEOUT     10000



extern void i2c_Init_2(uint16_t mode);
extern void i2c_start_2(uint8_t rw_bit);
extern void i2c_Stop_2(void);
extern uint32_t EEPROM_datawrite(uint16_t addrs, uint32_t data, uint16_t bytes_val);
extern uint32_t EEPROM_dataread(uint16_t addrs, uint16_t byte_val);

///**************************previous data parameters************************************/
//#define EEPROM_SOFTWARE_VERSION			0//VERSION                           //2 Byte
//
#define  TEST_MEMORY                   0X01                             // 1byte
////**********************************Menu_Setting***************************************
#define  EEPROM_default_garment        TEST_MEMORY+1  // 1 byte
#define  EEPROM_single_garm_mode       EEPROM_default_garment+1         // 1byte
#define  EEPROM_interval_time		   EEPROM_single_garm_mode+1        // 1byte
#define  EEPROM_SMART_MODE             EEPROM_interval_time+1 			// 1byte
#define  EEPROM_battery_Indication     EEPROM_SMART_MODE+1             // 1byte
#define  EEPROM_default_time_display   EEPROM_battery_Indication+1      // 1byte
#define  EEPROM_charge_mode			   EEPROM_default_time_display+1	// 1byte
#define  EEPROM_default_target_time    EEPROM_charge_mode+1   			// 2byte
#define  EEPROM_standby_mode		   EEPROM_default_target_time+2     // 1byte
#define  EEPROM_nibp_measure           EEPROM_standby_mode+1			// 1byte


////**********************************Service_Setting***************************************
#define EEPROM_last_saved_hour		EEPROM_nibp_measure+1    // 2byte
#define EEPROM_current_version		EEPROM_last_saved_hour+2 // 2byte
#define EEPROM_mfd_Month			EEPROM_current_version+2 // 1byte
#define EEPROM_mfd_year             EEPROM_mfd_Month+1       // 1byte
#define EEPROM_serialNumber		    EEPROM_mfd_year+1        // 2byte
#define EEPROM_lsd_Month            EEPROM_serialNumber+2    // 1byte
#define EEPROM_lsd_year             EEPROM_lsd_Month+1       // 1byte
#define EEPROM_already_saved_min    EEPROM_lsd_year+1        // 1byte

#define EEPROM_BASE_PSI  			EEPROM_already_saved_min+1 //2byte   // remove in future

////**********************************rental_hours***************************************
#define EEPROM_already_saved_min_lock   EEPROM_BASE_PSI+2               // 1 byte
#define EEPROM_last_saved_hour_lock     EEPROM_already_saved_min_lock+1 // 2 byte
#define EEPROM_total_hour_locked 		EEPROM_last_saved_hour_lock+2   // 2 byte
////**********************************rental_days***************************************

#define EEPROM_TOTAL_LOCKED_DAYS        EEPROM_total_hour_locked+2 // 2 byte

#define EEPROM_LOCKED_DAY				EEPROM_TOTAL_LOCKED_DAYS+2 // 1 byte
#define EEPROM_LOCKED_MONTH				EEPROM_LOCKED_DAY+1        // 1 byte
#define EEPROM_LOCKED_YEAR				EEPROM_LOCKED_MONTH+1      // 2 byte

#define EEPROM_0MMHG_STORE_VALUE        EEPROM_LOCKED_YEAR+2      //  2 byte

#endif
/*****************************************************************
					        									End of file
******************************************************************/

