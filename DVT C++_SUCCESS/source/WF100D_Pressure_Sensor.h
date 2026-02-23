/*
 * WF100D_Pressure_Sensor.h
 *
 *  Created on: 12-May-2025
 *      Author: Software4
 */
#ifndef WF100D_PRESSURE_SENSOR_H
#define WF100D_PRESSURE_SENSOR_H

#include <stdio.h>
#include "stdint.h"
//#include "Header.h"

//#ifndef NULL
//#define NULL 0
//#endif

#define I2SCHL 75
#define I2SCLL 75

#define I2C_PINSEL            LPC_PINCON->PINSEL1

#define I2C_FUNCMASK          0X03C00000
#define I2C_FUNCBIT           0X01400000

//    24c512 SETTINGS   //

#define M24C512_ADDR        0
#define DATA_ADDR           0

//    I2C CONTROL CLEAR FLAG    //

#define I2C_FLAG_AAC         (1<<2)
#define I2C_FLAG_SIC         (1<<3)
#define I2C_FLAG_STAC        (1<<5)
#define I2_FLAGC_I2ENC       (1<<6)

//    I2C CONTROL SET FLAG    //

#define  I2C_FLAG_AA        (1<<2)
#define  I2C_FLAG_SI        (1<<3)
#define  I2C_FLAG_STO       (1<<4)
#define  I2C_FLAG_STA       (1<<5)
#define  I2C_FLAG_I2EN      (1<<6)

//---- I2C Speed
#define  I2C_SPEED_100   0
#define  I2C_SPEED_400   1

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

extern float filtered;
//--- EEPROM 24xx write timeout ( > 5 mS)
extern uint8_t p_error_flag;

#define  I2C_WR_24XX_TIMEOUT     10000

extern void i2c_Init(uint16_t mode);

extern uint32_t WF100D_datawrite(uint16_t addrs1, uint32_t data, uint16_t bytes_val);
extern uint32_t WF100D_dataread(uint16_t addrs, uint16_t byte_val);

extern uint16_t get_raw_adc();
extern void init_pressure_sensor();
extern uint16_t read_smoothed_pressure();
//extern void calibrate_zero_psi();

extern uint16_t samplings_TEMP(uint16_t ADC_value);

extern void find_store_value();

class calibration
{
public:
    void run();
    uint8_t wait_time = 0;

    uint16_t calib_mmhg_adc[4];
      uint16_t edited_pressure[4];

private:
    bool loop = false;
    uint16_t live_pressure = 0;
    uint16_t live_adc = 0;


    bool edit_flag = false;
    uint8_t stage = 0;

    void initialization();
    void display();
    void auto_press_genrate();
    void zero_mmhg_calibration_step();
    void auto_press_genrate(uint16_t target_pressure);
    void mmhg_calibration_step(uint16_t target_pressure);
    void dummy_screen();
    void handle_keys();
    void edit_pressure(uint16_t &number);
};

extern calibration WF_100D_press;


/*****************************************************************
					        									End of file
******************************************************************/


#endif // WF100D_PRESSURE_SENSOR_H

