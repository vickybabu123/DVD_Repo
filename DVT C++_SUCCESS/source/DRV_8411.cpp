/*
 * DRV_8411.c
 *
 *  Created on: 21-Sep-2024
 *      Author: Software4
 */
//#define version 0.1 // UART transmission completed TRANSMITTER & RECEIVER- 17-12-2024.
#define version 0.2

#include "board.h"
#include "DRV_8411.h"

#define  MOTOR_FAULT    (1<<27)
#define  MOTOR_FAULT1    (1<<9)

//#define  MOTOR_INPUT1
#define  MOTOR_INPUT1   (1<<30)

#define  MOTOR_SLEEP 	(1<<28)
#define  MOTOR_SLEEP1 	(1<<30)

void DRV_8411_init();
void DRV_8411_on();
void DRV_8411_off();

void DRV_8411_init()
{
	IOCON->PIO[0][30]=0X100; // MOTOR_INPUT1
	GPIO->DIR[0]|= MOTOR_INPUT1;
}

void DRV_8411_on()
{
	GPIO->CLR[0]|=MOTOR_INPUT1;
}

void DRV_8411_off()
{
	GPIO->SET[0]|=MOTOR_INPUT1;

}
