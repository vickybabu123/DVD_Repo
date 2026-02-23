/*
 * IO_EXPANDER_TCA9535.h
 *
 *  Created on: 11-Aug-2025
 *      Author: Software4
 */

#ifndef IO_EXPANDER_TCA9535_H_
#define IO_EXPANDER_TCA9535_H_

extern uint8_t io_slave_add;
extern uint8_t IO_data[8];
extern uint8_t IO_read[8];

#define MOTOR_VOLTAGE_MAX()  	{IO_data[0]=1;IO_data[1]=1;IO_data[2]=1;}
#define MOTOR_VOLTAGE_MED()  	{IO_data[0]=1;IO_data[1]=1;IO_data[2]=0;}
#define MOTOR_VOLTAGE_MIN()  	{IO_data[0]=1;IO_data[1]=0;IO_data[2]=0;}

#define LOAD_SW_ENABLE()		 	{IO_data[3]=1;}
#define LOAD_SW_DISABLE()     	{IO_data[3]=0;}

#define FAST_CHARGE_ENABLE()      {IO_data[4]=0;}
#define FAST_CHARGE_DISABLE()	  {IO_data[4]=1;}

#define RED_LED_ENABLE()			{IO_data[6]=1;}
#define RED_LED_DISABLE()			{IO_data[6]=0;}

#define GREEN_LED_ENABLE()		{IO_data[7]=1;}
#define GREEN_LED_DISABLE()		{IO_data[7]=0;}

extern void init_IO_TCA9535();

extern uint32_t IO_TCA9535_datawrite(uint16_t addrs1, uint32_t data, uint16_t bytes_val);
extern uint32_t IO_TCA9535_dataread(uint16_t addrs, uint16_t byte_val);

extern void READ_TCA9535(uint8_t IO_data[8]);

extern void CONFIG_TCA9535();

#endif /* IO_EXPANDER_TCA9535_H_ */
