#include "LPC55S16.h"



extern uint32_t data[20];
extern uint32_t data1[2];
extern uint32_t uln[20];
extern uint8_t count;
extern const uint8_t DL[8]; //dl0 to dl 7
extern int b;
extern uint8_t counter[5];
extern uint8_t vol_lvl[6];

// SEVEN SEGMENT
extern uint32_t data2;
// alarm  led
extern uint32_t data3[30];
extern uint32_t uln3[30];


#define WITHDP          0x80
#define WITHOUTDP       0x7F

#define ALL_LED_OFF    dispbuffer[4]=0x00;
#define GREEN_LED_ON   dispbuffer[4]=0x10;
#define RED_LED_ON     dispbuffer[4]=0x20;
#define ORANGE_LED_ON  dispbuffer[4]=0x30;

#define LEG_OUTLINE_ON()	{data[0]=1<<DL[0]; uln[0]=1<<DL[4]|1<<DL[5]|1<<DL[6]|1<<DL[7];data[1]=1<<DL[1]; uln[1]=1<<DL[4]|1<<DL[5]|1<<DL[6];}		//DL - P1_20
#define LEG_OUTLINE_OFF()	{data[0]&=~(1<<DL[0]); uln[0]&=~(1<<DL[4]); uln[0]&=~(1<<DL[5]); uln[0]&=~(1<<DL[6]); uln[0]&=~(1<<DL[7]);data[1]&=~(1<<DL[1]); uln[1]&=~(1<<DL[4]);uln[1]&=~(1<<DL[5]);uln[1]&=~(1<<DL[6]);}

#define THIGH_WHITE_ON()	{ data[2]=1<<DL[1];     uln[2]=1<<DL[7];       data[3]=1<<DL[2];     uln[3]=1<<DL[5];    }
#define THIGH_WHITE_OFF()	{ data[2]&=~(1<<DL[1]); uln[2]&=~(1<<DL[7]);   data[3]&=~(1<<DL[2]); uln[3]&=~(1<<DL[5]);}

#define THIGH_RED_ON()	{ data[2]=1<<DL[2];     uln[2]=1<<DL[4];       data[3]=1<<DL[2];     uln[3]=1<<DL[6];    }
#define THIGH_RED_OFF()	{ data[2]&=~(1<<DL[2]); uln[2]&=~(1<<DL[4]);   data[3]&=~(1<<DL[2]); uln[3]&=~(1<<DL[6]);}

#define CALF_WHITE_ON()		{ data[4]=1<<DL[2]; uln[4]=1<<DL[7];}
#define CALF_WHITE_OFF()	{ data[4]&=~(1<<DL[2]); uln[4]&=~(1<<DL[7]);}

#define CALF_RED_ON()		{data[4]=1<<DL[3]; uln[4]=1<<DL[4];}
#define CALF_RED_OFF()		{data[4]&=~(1<<DL[3]); uln[4]&=~(1<<DL[4]);}

#define FOOT_WHITE_ON()		{ data[5]=1<<DL[3]; uln[5]=1<<DL[5];}
#define FOOT_WHITE_OFF()	{ data[5]&=~(1<<DL[3]); uln[5]&=~(1<<DL[5]);}

#define FOOT_RED_ON()		{ data[6]=1<<DL[3]; uln[6]=1<<DL[6];}
#define FOOT_RED_OFF()		{ data[6]&=~(1<<DL[3]); uln[6]&=~(1<<DL[6]);}

#define KEY_VOL_ON(X)		{data1[0]|=(X<<10);}
#define KEY_VOL_OFF(X)		{data1[0]&=~(X<<10);}

#define ALL_KEYPAD_LED_ON()		{ data1[1]=(7<<DL[5]);}
#define ALL_KEYPAD_LED_OFF()		{ data1[1]&=~(7<<DL[5]);}
/**/


/*new cake end*/

// row 11 col 1 to 12
#define PRESSURE_ON()		{data3[0]|=(1<<25); uln3[0]|=(1<<17) |(1<<18);}// data pressure
#define PRESSURE_OFF()    {data3[0]&=~(1<<25); uln3[0]&=~((1<<17) |(1<<18));}// data pressure

#define SLASH_ON()		{data3[0]|=(1<<25); uln3[0]|=(1<<19);} // data slash
#define SLASH_OFF()    {data3[0]&=~(1<<25); uln3[0]&=~(1<<19);} // data slash

#define SYS_ON()		{data3[0]|=(1<<25); uln3[0]|=(1<<20); }// data sys
#define SYS_OFF()	    {data3[0]&=~(1<<25); uln3[0]&=~(1<<20);} // data sys

#define DIA_ON()	    {data3[0]|=(1<<25); uln3[0]|=(1<<21);} // data dia
#define	DIA_OFF()       {data3[0]&=~(1<<25); uln3[0]&=~(1<<21);} // data dia

#define TIME_ON()		{data3[0]|=(1<<25); uln3[0]|=(1<<22); }// data time
#define TIME_OFF()		{data3[0]&=~1<<25; uln3[0]&=~(1<<22); }// data time

#define ELAPSED_ON()		{data3[0]|=1<<25; uln3[0]|=(1<<23); }// data elapsed
#define ELAPSED_OFF()       {data3[0]&=~1<<25; uln3[0]&=~(1<<23); }// data elapsed


#define REMAIN_ON()		 {data3[0]|=(1<<25); uln3[1]|=(1<<17); }// data remaining
#define REMAIN_OFF()      {data3[0]&=~(1<<25); uln3[1]&=~(1<<17); }// data remaining

#define TARGET_ON()		 {data3[0]|=(1<<25); uln3[1]|=(1<<18);} // data target
#define TARGET_OFF()	{data3[0]&=~(1<<25); uln3[1]&=~(1<<18);} // data target

#define COLON_ON()		 {data3[0]|=(1<<25); uln3[1]|=(1<<19);} // data comma
#define COLON_OFF()      {data3[0]|=(1<<25); uln3[1]&=~(1<<19);}

#define HOUR_ON()		 {data3[0]|=(1<<25); uln3[1]|=(1<<20);}  // data hour
#define HOUR_OFF()        {data3[0]&=~(1<<25); uln3[1]&=~(1<<20);}  // data hour

#define HH_MIN_ON()		 { data3[0]|=(1<<25); uln3[1]|=(1<<21);} // data hour_min
#define HH_MIN_OFF()      { data3[0]&=~(1<<25); uln3[1]&=~(1<<21);} // data hour_min




//		// row 12 col 1 to 12
#define MIN_ON()		 { data3[1]|=(1<<18); uln3[2]|=(1<<17); }// |(1<<18);// data sec min
#define MIN_OFF()        { data3[1]|=(1<<18); uln3[2]&=~(1<<17); }

#define SECS_ON()		 { data3[1]|=(1<<18); uln3[2]|=(1<<18); } // data sec sec
#define SECS_OFF()       { data3[1]|=(1<<18); uln3[2]&=~(1<<18) ;} // data sec sec
//
#define BATTERY_ON()	  { data3[1]|=(1<<18); uln3[2]|=(1<<21); }// data battery
#define BATTERY_OFF()	 { data3[1]|=(1<<18); uln3[2]&=~(1<<21); }

#define B_LVL4_ON()			{data3[1]|=(1<<18); uln3[2]|=(1<<22);} // data bt point 4
#define B_LVL4_OFF()		{data3[1]|=(1<<18); uln3[2]&=~(1<<22);} // data bt point 4

#define B_LVL5_ON()		{	data3[1]|=(1<<18); uln3[2]|=(1<<23); }// data bt point 5
#define B_LVL5_OFF()	{	data3[1]|=(1<<18); uln3[2]&=~(1<<23); }// data bt point 5
//
#define L_RGB_RED_ON()			{data3[1]|=(1<<18); uln3[3]|=(1<<17); }// data bottom left side red
#define L_RGB_RED_OFF()			{data3[1]&=~(1<<18); uln3[3]&=~(1<<17); }// data bottom left side red

#define R_RGB_RED_ON()			{data3[1]|=(1<<18); uln3[3]|=(1<<18);} // data bottom right side red
#define R_RGB_RED_OFF()				{data3[1]&=~(1<<18); uln3[3]&=~(1<<18);} // data bottom right side red

#define B_LVL_1_RED_ON()		{data3[1]|=(1<<18); uln3[3]|=(1<<19); }// data bt point 1 red
#define B_LVL_1_RED_OFF()		{data3[1]|=(1<<18); uln3[3]&=~(1<<19); }// data bt point 1 red

#define B_LVL_2_RED_ON()		data3[1]|=(1<<18); uln3[3]|=(1<<20); // data bt point 2 red
#define B_LVL_2_RED_OFF()		data3[1]|=(1<<18); uln3[3]&=~(1<<20); // data bt point 2 red

#define B_LVL_3_RED_ON()		data3[1]|=(1<<18); uln3[3]|=(1<<21); // data bt point 3 red
#define B_LVL_3_RED_OFF()		data3[1]|=(1<<18); uln3[3]&=~(1<<21); // data bt point 3 red
//
//		// row 13 col 1 to 12
//
//
#define HI_PRES_ON()   {data3[2]|=(1<<19); uln3[4]|=(1<<19)|(1<<20); }// data high pressure
#define HI_PRES_OFF()  {data3[2]&=~(1<<19); uln3[4]&=~((1<<19)|(1<<20)); }// data high pressure

#define LO_PRES_ON()	{data3[2]|=(1<<19); uln3[4]|=(1<<21)|(1<<22); }// data low pressure
#define LO_PRES_OFF()   {data3[2]&=~(1<<19); uln3[4]&=~((1<<21)|(1<<22)); }

#define WRNG_GAR_ON()	 {data3[2]|=(1<<19); uln3[4]|=(1<<23); /*wrong garment-1*/data3[3]|=1<<20; uln3[6]|=(1<<17);}// data wrong garment-2
#define WRNG_GAR_OFF()	 {data3[2]&=~(1<<19); uln3[4]&=~(1<<23); /*wrong garment-1*/data3[3]&=~1<<20; uln3[6]&=~(1<<17);}
//
#define L_RGB_GREEN_ON()		 {data3[2]|=(1<<19); uln3[5]|=(1<<17); }// data bottom left side green
#define L_RGB_GREEN_OFF() 		{data3[2]&=~(1<<19); uln3[5]&=~(1<<17); }

#define R_RGB_GREEN_ON()		{data3[2]|=(1<<19); uln3[5]|=(1<<18);} // data bottom right side green
#define R_RGB_GREEN_OFF()		{data3[2]&=~(1<<19); uln3[5]&=~(1<<18);} // data bottom right side green

#define B_LVL_1_GREEN_ON()		{data3[2]|=(1<<19); uln3[5]|=(1<<19); }// data bt point 1 green
#define B_LVL_1_GREEN_OFF()     {data3[2]|=(1<<19); uln3[5]&=~(1<<19);} // data bt point 1 green

#define B_LVL_2_GREEN_ON()		{data3[2]|=(1<<19); uln3[5]|=(1<<20);} // data bt point 2 green
#define B_LVL_2_GREEN_OFF()		{data3[2]|=(1<<19); uln3[5]&=~(1<<20);} // data bt point 2 green

#define B_LVL_3_GREEN_ON()		{data3[2]|=(1<<19); uln3[5]|=(1<<21); }// data bt point 3 green
#define B_LVL_3_GREEN_OFF()    { data3[2]|=(1<<19); uln3[5]&=~(1<<21);} // data bt point 3 green


//		// row 14 col 1 to 12
#define NO_GAR_ON()				{data3[3]|=(1<<20); uln3[6]|=(1<<18)|(1<<19);}// data no garment
#define NO_GAR_OFF()			{data3[3]&=~(1<<20); uln3[6]&=~((1<<18)|(1<<19));}// data no garment

#define BATT_LOW_ON()			{data3[3]|=(1<<20); uln3[6]|=(1<<22)|(1<<23); }// data battery low
#define BATT_LOW_OFF()          {data3[3]&=~(1<<20); uln3[6]&=~((1<<22)|(1<<23));} // data battery low
//
//
#define L_RGB_BLUE_ON()	       {data3[3]|=(1<<20); uln3[7]|=(1<<17);} // data bottom left side blue
#define L_RGB_BLUE_OFF()       {data3[3]&=~(1<<20); uln3[7]&=~(1<<17);} // data bottom left side blue

#define R_RGB_BLUE_ON()		{data3[3]|=(1<<20); uln3[7]|=(1<<18); }// data bottom right side blue
#define R_RGB_BLUE_OFF()     {data3[3]&=~(1<<20); uln3[7]&=~(1<<18); }// data bottom right side blue

#define B_LVL_1_BLUE_ON()	{data3[3]|=(1<<20); uln3[7]|=(1<<19);} // data bt point 1 blue
#define B_LVL_1_BLUE_OFF()  {data3[3]&=~(1<<20); uln3[7]&=~(1<<19);}

#define B_LVL_2_BLUE_ON()	{data3[3]|=(1<<20); uln3[7]|=(1<<20); } // data bt point 2 blue
#define B_LVL_2_BLUE_OFF()  {data3[3]&=~(1<<20); uln3[7]&=~(1<<20); } // data bt point 2 blue

#define B_LVL_3_BLUE_ON()    {data3[3]|=(1<<20); uln3[7]|=(1<<21); }// data bt point 3 blue
#define B_LVL_3_BLUE_OFF()  {data3[3]&=~(1<<20); uln3[7]&=~(1<<21); }// data bt point 3 blue
//
//		//row 15 col 1 to 4
//
#define FALL_DET_ON()		{data3[4]|=(1<<21); uln3[8]|=(1<<19)|(1<<20); }// data fall detedted - good
#define FALL_DET_OFF()    	{data3[4]&=~(1<<21); uln3[8]&=~((1<<19)|(1<<20)); }// data fall detedted - good
//
//
//   //   some white & orange are affecting so we seperated
//
#define MAINS_ON()		{data3[5]|=(1<<18); uln3[9]|=(1<<19);} // data mains -orange solo
#define MAINS_OFF()     {data3[5]&=~(1<<18); uln3[9]&=~(1<<19);} // data mains -orange solo

#define MUTE_ON()		{ data3[5]|=(1<<18); uln3[9]|=(1<<20); }// data mute  -orange solo
#define MUTE_OFF()      { data3[5]|=(1<<18); uln3[9]&=~(1<<20); }// data mute  -orange solo
//
////
//
#define ERROR_ON()	   { data3[6]|=(1<<19); uln3[10]|=(1<<17); }// |(1<<18);// data error - solo
#define ERROR_OFF()    { data3[6]|=(1<<19); uln3[10]&=~(1<<17); }

//#define STANDBY_ON()   { data3[6]|=(1<<21); uln3[10]|=(1<<17)|(1<<18); }// data std mode - solo
//#define STANDBY_OFF()   { data3[6]&=~(1<<21); uln3[10]&=~(1<<17)|(1<<18); }

#define ALARM_ON()		{ data3[6]|=(1<<19); uln3[10]|=(1<<18); }// data alarm - solo
#define ALARM_OFF()     { data3[6]|=(1<<19); uln3[10]&=~(1<<18); }

 // ERROR & ALARM PROBLEM STARTED

#define STANDBY_ON()   { data3[7]|=(1<<21); uln3[11]|=(1<<17)|(1<<18); }// data std mode - solo
#define STANDBY_OFF()   { data3[7]&=~(1<<21); uln3[11]&=~((1<<17)|(1<<18)); }
// ERROR & ALARM PROBLEM ENDED
//
#define ALM_NR_TAR_ON()		{	data3[7]|=(1<<20); uln3[11]|=(1<<20)|(1<<21); }// data near target
#define ALM_NR_TAR_OFF()   {	data3[7]&=~(1<<20); uln3[11]&=~((1<<20)|(1<<21)); }


#define BAT_FULL_GREEN()   {B_LVL_1_GREEN_ON();B_LVL_2_GREEN_ON();B_LVL_3_GREEN_ON();B_LVL4_ON();B_LVL5_ON();}



extern uint32_t dispbuffer[30];
extern uint32_t LEDbuffer[3];
extern uint32_t LEDblink[3];
extern uint8_t displayindex;

extern unsigned char disp_code[];
// extern void delay_msec(uint16_t ms);
extern void segment_init();
extern void print_number(unsigned int units, unsigned char u_size,
        unsigned char decimal, unsigned char d_size, unsigned char pos);
extern void print_decimal_number_lcd(uint32_t n,uint8_t no_of_decimal,uint8_t pos);
extern void print_load(char pos, uint8_t	value);
extern void print_string(char pos,const char *s);
extern void drop_cnt_led(void);
extern void __7_Seg_loading_pattern(uint8_t loop, uint8_t Style, uint8_t no_of_segment);
extern void LED_selfttest(uint8_t count);

extern void print_time(unsigned int units, unsigned char u_size,
        unsigned char decimal, unsigned char d_size, unsigned char pos);
extern void convert_number_time(unsigned int units, unsigned char u_size,
                unsigned char decimal, unsigned char d_size, unsigned char *s);



