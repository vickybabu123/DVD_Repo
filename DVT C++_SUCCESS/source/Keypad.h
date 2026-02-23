
#include "LPC55S16.h"
#ifndef KEYPAD_H_
#define KEYPAD_H_



#define Column1  1<<7
#define Column2  1<<27
#define Column3  1<<28
#define Column4  1<<29


#define Row1 1<<0
#define Row2 1<<3
#define Row3 1<<8
#define Row4 1<<31

#define KEY_SC_PIN  KEY_PORT_SCAN
#define KEY_PORT_SCAN  ((GPIO->PIN[0] & (Column1 | Column2 | Column3 | Column4)) | \
                        (GPIO->PIN[1] & (Row1 | Row2 | Row3 | Row4)) \
						)
//0xB8000189
//0xB8000189  B800 0108
//********************************NEON_S KEYPAD_VALUES***********************//

#define PRESS_UP_KEY		    3087008008
#define TIME_DOWN_KEY	        2952790408
#define VOL_UP_KEY		        2818572680
#define THIGH_KEY               2550137224

#define PRESS_DOWN_KEY	        3087008001
#define TIME_UP_KEY		        2952790401
#define MUTE_KEY                2818572673
#define CALF_KEY                2550137217

#define CLEAR_KEY               3087007753
#define MENU_KEY            	2952790153
#define VOL_DOWN_KEY	        2818572425
#define FOOT_KEY                2550136969


#define START_STOP_KEY      	939524361

#define MENU_CLEAR_KEY          2952790025

#define _150MHZ_CPU_FREQ_ 150000000

void Keypad_Init();
void keypad_function();




typedef struct
{
	uint8_t  on_flag;
	uint8_t  count1;//KEY FLAG
	uint8_t  count2;//KEY PRESSED FLAG

	uint16_t counter;

	uint32_t scan; // KEY_SCAN
	uint32_t value;//KEY.value
//	uint32_t prev_scan;
}Keys;



extern Keys KEY;



#endif /* KEYPAD_H_ */
