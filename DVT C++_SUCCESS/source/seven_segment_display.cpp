/*
 * seven_segment_display.c
 *
 *  Created on: 26-Dec-2023
 *      Author: Software4
 */
//#include "LPC804.h"
#include "segment_header.h"
#include "driver_timer.h"
#include "ctype.h"

#define BUFF 6
#define LATCH_1  GPIO->SET[0]|=1<<6;GPIO->CLR[0]|=1<<6;GPIO->SET[0]|=1<<6;GPIO->CLR[0]|=1<<6;
#define LATCH_2  GPIO->SET[0]|=1<<4;GPIO->CLR[0]|=1<<4;GPIO->SET[0]|=1<<4;GPIO->CLR[0]|=1<<4;
#define LATCH_3  GPIO->SET[0]|=1<<3;GPIO->CLR[0]|=1<<3;GPIO->SET[0]|=1<<3;GPIO->CLR[0]|=1<<3;
#define LATCH_4  GPIO->SET[0]|=1<<2;GPIO->CLR[0]|=1<<2;GPIO->SET[0]|=1<<2;GPIO->CLR[0]|=1<<2;
#define LATCH_5  GPIO->SET[0]|=1<<1;GPIO->CLR[0]|=1<<1;GPIO->SET[0]|=1<<1;GPIO->CLR[0]|=1<<1;
#define LATCH_6  GPIO->SET[0]|=1<<0;GPIO->CLR[0]|=1<<0;GPIO->SET[0]|=1<<0;GPIO->CLR[0]|=1<<0;

void allglow_disp();
uint32_t data[20];
uint32_t data1[2];
uint32_t uln[20];
uint8_t count=0;
const uint8_t DL[8]={10,11,12,13,14,15,16,17}; //dl0 to dl 7
int b;
uint8_t counter[5];
//uint8_t vol_lvl[6]={0,1,3,7,15,31};
uint8_t vol_lvl[6]={1,3,7,15,31};
// SEVEN SEGMENT
uint32_t data2;
// alarm  led
uint32_t data3[30];
uint32_t uln3[30];


uint32_t dispbuffer[30];		//4
//uint32_t LEDbuffer[3];
//uint32_t LEDblink[3];
uint8_t displayindex=0;
//uint8_t displayindex1=0;
uint8_t b_count;

extern uint32_t LED_buff[50];
extern uint32_t LED_buff1[4];
extern uint32_t LED_ULN[50];

uint32_t seg_enable_pin[5]={0x100000,0X200000,0X400000,0x800000,0x10<<20};

//uint32_t seg_enable_pin[5]={1<<20,1<<21,1<<22,1<<23,1<<24};

unsigned char disp_code[] = {
								 0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,  /* 0-9 */
								 0x77,0x77,0x7c,0x7c,0x39,0x58,0x5e,0x5e,0x79,0x7b,  /* a-e */
								 0x71,0x71,0x7d,0x6f,0x76,0x74,/*0x30*/0x06,0x04,0x0e,0x0e,  /* f-j */
								 0x70,0x70,0x38,0x38,0x00,0x00,0x54,0x54,0x3f,0x5c,  /* k-o */
								 0x73,0x73,0x67,0x67,0x50,0x50,0x6d,0x6d,0x00,0x78,  /* p-t */
								 0x3e,0x1c,0x1c,0x1c,0x00,0x00,0x00,0x00,0x66,0x66,  /* u-y */
								 0x5b,0x5b
                             };//61

//void delay_msec(uint16_t ms);
void segment_init();
void segment_display_latch();

void print_number(unsigned int units, unsigned char u_size,
        unsigned char decimal, unsigned char d_size, unsigned char pos);
void print_decimal_number_lcd(uint32_t n,uint8_t no_of_decimal,uint8_t pos);

void print_load(char pos, uint8_t	value);
void print_string(char pos, const char *s);
void drop_cnt_led(void);
void __7_Seg_loading_pattern(uint8_t loop, uint8_t Style, uint8_t no_of_segment);
void LED_selfttest(uint8_t count);
void convert_number1(unsigned char a, unsigned int units, unsigned char u_size,
                unsigned char decimal, unsigned char d_size, unsigned char *s);
void convert_number(unsigned int units, unsigned char u_size,
                unsigned char decimal, unsigned char d_size, unsigned char *s);


void print_time(unsigned int units, unsigned char u_size,
        unsigned char decimal, unsigned char d_size, unsigned char pos);
void convert_number_time(unsigned int units, unsigned char u_size,
                unsigned char decimal, unsigned char d_size, unsigned char *s);

void segment_init()// 07 SEGMENT
{
	//SYSCON->SYSAHBCLKCTRL0|=1<<6;//GPIO0 Enables clock for GPIO0 port registers
	//GPIO->DIR[0] |= 0xFF02010;
	//GPIO->DIR[0] |= 255 << 20 | 1<<13 | 1<<4; // 8 bit  data | enable latch | enable latch 1
}

/***Prints String in LCD***/
//void print_string_lcd(uint8_t *p, uint8_t pos)
//				{
//				uint16_t Range_check=0;
//
//
//				command_lcd(pos);
//				Range_check=pos;
//
//
//				while(*p!='\0')
//						{
//						//pos++;
//
//						if(pos<=0x93)
//								{
//								if(Range_check>0x93)
//										{
//										break;
//										}
//								}
//						else if(pos<=0xD3)
//								{
//								if(Range_check>0xD3)
//										{
//										break;
//										}
//								}
//								else if(pos<=0xA7)
//								{
//								if(Range_check>0xA7)
//										{
//										break;
//										}
//								}
//						else if(pos<=0xE7)
//								{
//								if(Range_check>0xE7)
//										{
//										break;
//										}
//								}
//						lcddata(*p++);
//						Range_check++;
//						}
//				}
//

/***Prints String in 7-Segment***/
void print_string(char pos,const  char *s) // RVD unsigned char  to char
				{
				uint8_t i,j,t1;
				uint8_t ch;
				uint8_t t;
				/*dispbuffer[0]=0;
				dispbuffer[1]=0;
				dispbuffer[2]=0;
				dispbuffer[3]=0;*/
				//delay_ms(1);
				i=0;j=pos-1;
				while(s[i])
						{
						/* Handle Special Characters */
						if (j>12)
								break;
						ch=s[i]&WITHOUTDP;                 /* Strip decimal point bit */

						if (ch=='.')
							{
							t1=j-1;
							dispbuffer[t1] |= 0x80;
							i++;
							continue;
							}
						if (ch==32)
							{
							dispbuffer[j++]=0x0;
							i++;
							continue;
							}
						if (ch=='-')
							{
							dispbuffer[j++]=0x40;
							i++;
							continue;
							}
						if (ch=='_')
							{
							dispbuffer[j++]=0x80;
							i++;
							continue;
							}
						if (ch=='~')
							{
							dispbuffer[j++]=0x10;
							i++;
							continue;
							}
						if (ch=='?')
							{
							dispbuffer[j++]=0x35;
							i++;
							continue;
							}
						if (ch=='|')
							{
							dispbuffer[j++]=0x3;
							i++;
							continue;
							}

						/* Handle Digits */
						if (isdigit(ch))
								{
								dispbuffer[j++]=disp_code[ch-48];
								i++;
								continue;
								}

						/* Handle Alphaphets */
						if (isalpha(ch))
								{
								if (isupper(ch))
										{      							/* Upper case letter */
// 										char t;
										t=ch-65;
										i++;
										dispbuffer[j++]=disp_code[10+t+t];
										continue;
										}
								else
										{                  	/* Lower case letter */
// 										char t;
										t=ch-97;i++;
										dispbuffer[j++]=disp_code[11+t+t];
										continue;
										}
								}
						else
								dispbuffer[j++]=0;
						}
				i=0;
				while (s[i])
						{
// 						char t;
						t=pos+i-1;
						if (s[i]&WITHDP)
								dispbuffer[t]|=8;
						i++;
						}
				}

/***Prints number in 7-Segment***/
void print_number(unsigned int units, unsigned char u_size,
        unsigned char decimal, unsigned char d_size, unsigned char pos)
				{
				unsigned char str[8];
				convert_number(units, u_size, decimal, d_size, str);
				//delay_msec(1);
				print_string(pos, (const char*)str);
				}

//void print_load(unsigned int units, unsigned char u_size,
//        unsigned char decimal, unsigned char d_size, unsigned char pos)
//				{
//				print_string(pos, str);
//				}

void convert_number(unsigned int units, unsigned char u_size,
                unsigned char decimal, unsigned char d_size, unsigned char *s)
{
		unsigned char j;
		unsigned int size = u_size + d_size;
		if(d_size)
		{
		s[size+1] = '\0';
		for(j=d_size; (j>0)&&(decimal!=0); j--)
		{
		s[size--] = 48 + decimal%10;
		decimal /= 10;
		}
		while(j>0)
		{
		s[size--] = '0';
		j--;
		}
		s[size--] = '.';
		}
		else
		s[size--] = '\0';
		if(!units)
		{
		s[size--] = '0';
		j = u_size - 1;
		}
		else
		{
		for(j=u_size; (j>0)&&(units!=0); j--)
		{
		s[size--] = 48 + units%10;
		units /= 10;
		}
		}
		while(j>0)
		{
		s[size--] = ' ';
		j--;
		}
}


void print_number1(unsigned char a, unsigned int units, unsigned char u_size,
        unsigned char decimal, unsigned char d_size, unsigned char pos)
{
		unsigned char str[8];
		convert_number1(a, units, u_size, decimal, d_size, str);
		print_string(pos, (const char*)str);
}


void convert_number1(unsigned char a, unsigned int units, unsigned char u_size,
                unsigned char decimal, unsigned char d_size, unsigned char *s)
{
		unsigned char j;
		unsigned int size = u_size + d_size;
		if(d_size)
		{
			s[size+1] = '\0';
			for(j=d_size; (j>0)&&(decimal!=0); j--)
			{
				s[size--] = 48 + decimal%10;
				decimal /= 10;
			}
			while(j>0)
			{
				s[size--] = '0';
				j--;
			}
			s[size--] = '.';
		}
		else
		{
			s[size--] = '\0';
		}

		if(!units)
		{
			s[size--] = '0';
			j = u_size - 1;
		}
		else
		{
			for(j=u_size; (j>0)&&(units!=0); j--)
			{
				s[size--] = 48 + units%10;
				units /= 10;
			}
		}
		while(j>0)
		{
			if(a)
			{
				s[size--] = '-';
			}
			else
			{
				s[size--] = '0';
			}

			j--;
		}
}

/***Clears 7-Segment***/
void clrscr(void)
{
//delay2ms();
	//	delay_msec(2);
		print_string(1,(const char*)"    ");
}



void print_load(char pos, uint8_t	value)
				{
				uint8_t count		=	0;
// 				uint8_t count1	=	0;
				unsigned char load_code[8] = {0x01,0x02,0x04,0x08,0x10,0x20,0x01};

				count=pos-1;

				//while(value)
					{
					/* Handle Special Characters */

					//if (ch==32)
							{
							dispbuffer[count++]=load_code[value];
// 							count++;
							//	continue;
							}
					}
// 				i=0;
				}


void segment_display_latch()
{
	// leg part control
							GPIO->CLR[1]|=0x3FC00;
							LATCH_1
							GPIO->SET[1]|=(data[counter[0]]|uln[counter[0]]) & ( 0x3FC00 );
							LATCH_1
							counter[0]++;
							if(counter[0]>=7) counter[0]=0;

							 // KEY PAD PART
							GPIO->CLR[1]|=0x3FC00;
							LATCH_6
							GPIO->SET[1]|=(data1[counter[1]]) & ( 0x3FC00 );
							LATCH_6
							counter[1]++;
							if(counter[1]>=2) counter[1]=0;


						   // SEVEN SEGMENT & ERROR LATCH CLEAR

							GPIO->CLR[1]|=(0X3FC0000); //18-25 DMO-DM7
							LATCH_2
							LATCH_3
							GPIO->CLR[0]|=(0XFE0000);  //17-23 DMO-DM7
							LATCH_4
							LATCH_5


							data2 = 0x00000000;
							if(displayindex < 12)
							{
								data2 |= (dispbuffer[displayindex]<<18);
							}


							GPIO->SET[1] |=(data2 & 0X1FC0000); // 18 TO 24 SEG DATA
							LATCH_2

							if(displayindex<=6)
							{
								GPIO->CLR[0]|=(0XFE0000);
								GPIO->SET[0] |=(1<<(17+displayindex));
								LATCH_4
								//GPIO->CLR[0] |=(1<<(17+displayindex));
							}
							else if ((displayindex >=7) &&  (displayindex < 12))
							{
								GPIO->CLR[0]|=(0XFE0000);
								GPIO->SET[0] |=(1<<(17+(displayindex-7)));
								LATCH_5
								GPIO->CLR[0] |=(1<<(17+(displayindex-7)));
							}

							/////////////////////////////////////
							/////////////////////////////////////
							if ((displayindex >= 12) && (displayindex <= 17))
							{
								GPIO->SET[1]|=data3[0]; // 20 supp
								LATCH_2
								GPIO->SET[0]|=uln3[0];  // 1-7  gnd
								LATCH_4
							}
							if ((displayindex >= 18) && (displayindex <= 23))
							{
								GPIO->SET[1]|=data3[0]; // 20 supp
								LATCH_2
								//GPIO->CLR[1]|=data3[0];

								GPIO->SET[0]|=uln3[1];  // 8-12 gnd
								LATCH_5
								//GPIO->CLR[0]|=uln3[1];
							}
							/////////////////////////////////////
							 if ((displayindex >= 24) && (displayindex <= 29))
							{
								GPIO->SET[1]|=data3[1]; // 21 supp
								LATCH_3
								GPIO->SET[0]|=uln3[2]; // 1-7  gnd
								LATCH_4
							}
							 if ((displayindex >= 30) && (displayindex <= 35))
							{
								GPIO->SET[1]|=data3[1]; // 21 supp
								LATCH_3
								GPIO->SET[0]|=uln3[3]; // 8-12 gnd
								LATCH_5
							}
							 if ((displayindex >= 36) && (displayindex <= 41))
							{
								GPIO->SET[1]|=data3[2]; // 22 supp
								LATCH_3
								GPIO->SET[0]|=uln3[4]; //  // 1-7  gnd
								LATCH_4
							}
							 if ((displayindex >= 42) && (displayindex <= 47))
							{
								GPIO->SET[1]|=data3[2]; // 22 supp
								LATCH_3
								GPIO->SET[0]|=uln3[5]; // 8-12 gnd
								LATCH_5
							}
							 if ((displayindex >= 48) && (displayindex <= 53))
							{
								GPIO->SET[1]|=data3[3]; // 23 supp
								LATCH_3
								GPIO->SET[0]|=uln3[6]; // // 1-7  gnd
								LATCH_4
							}
							 if ((displayindex >= 54) && (displayindex <= 59))
							{
								GPIO->SET[1]|=data3[3]; // 23 supp
								LATCH_3
								GPIO->SET[0]|=uln3[7]; // 8-12 gnd
								LATCH_5
							}
							 if ((displayindex >= 60) && (displayindex <= 65))
							{
								GPIO->SET[1]|=data3[4]; // 24 supp
								LATCH_3
								GPIO->SET[0]|=uln3[8]; // // 1-7  gnd
								LATCH_4
							}
							 if ((displayindex >= 66) && (displayindex <= 71))
							{
								GPIO->SET[1]|=data3[5]; // 24 supp
								LATCH_3
								GPIO->SET[0]|=uln3[9]; // // 1-7  gnd
								LATCH_4
							}
							 if ((displayindex >= 72) && (displayindex <= 77))
							{
								GPIO->SET[1]|=data3[6]; // 24 supp
								LATCH_3
								GPIO->SET[0]|=uln3[10]; // // 1-7  gnd
								LATCH_4
							}
							 if ((displayindex >= 78) && (displayindex <= 83))
							{
								GPIO->SET[1]|=data3[7]; // 24 supp
								LATCH_3
								GPIO->SET[0]|=uln3[11]; // // 1-7  gnd
								LATCH_4
							}

							displayindex++;
							if(displayindex>83)displayindex=0;
							//delay_ms(1);

}
/***Prints number in 7-Segment***/
void print_time(unsigned int units, unsigned char u_size,
        unsigned char decimal, unsigned char d_size, unsigned char pos)
				{
				unsigned char str[8];
				convert_number_time(units, u_size, decimal, d_size, str);
				//delay_msec(1);
				print_string(pos, (const char*)str);
				}
void convert_number_time(unsigned int units, unsigned char u_size,
                unsigned char decimal, unsigned char d_size, unsigned char *s)
{
		unsigned char j;
		unsigned int size = u_size + d_size;
		if(d_size)
		{
		s[size+1] = '\0';
		for(j=d_size; (j>0)&&(decimal!=0); j--)
		{
		s[size--] = 48 + decimal%10;
		decimal /= 10;
		}
		while(j>0)
		{
		s[size--] = '0';
		j--;
		}
		s[size--] = '.';
		}
		else
		s[size--] = '\0';
		if(!units)
		{
		s[size--] = '0';
		j = u_size - 1;
		}
		else
		{
		for(j=u_size; (j>0)&&(units!=0); j--)
		{
		s[size--] = 48 + units%10;
		units /= 10;
		}
		}
		while(j>0)
		{
		s[size--] = '0';
		j--;
		}

}
void allglow_disp()
{
	for(int pin=10;pin<=25;pin++)  //DL_0-DL_7  // DM_0-DM_7
			{
				GPIO->SET[1]|=1<<pin;
			}

		for(int pin=17;pin<=23;pin++)  //DM_8 - DM_14
			{
				GPIO->SET[0]|=1<<pin;
			}

			LATCH_1
			LATCH_2
			LATCH_3
			LATCH_4
			LATCH_5
			LATCH_6
 }
