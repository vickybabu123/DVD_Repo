/*
 * WF100D_Pressure_Sensor.cpp
 *
 *  Created on: 12-May-2025
 *      Author: Software4
 */

#include "LPC55S16.h"
#include "stdio.h"
#include "fsl_clock.h"
#include "WF100D_Pressure_Sensor.h"
#include "Driver_Timer.h"
#include "segment_header.h"
#include "Keypad.h"
#include  "sound.h"
#include "power_functions.h"
#include "battery_24600.h"
#include "alarm_functions.h"
#include "SPI.h"
#include "DRV_8411.h"
#include "segment_header.h"
#include "I2C_Driver.h"

#define	FLEXCOMM_INDEX	    1
#define I2C_SLAVE_ADD		0xDA//0xDA
#define WRITE_BIT			0x00
#define READ_BIT			0x01


uint8_t strain_sec_count;
uint16_t store_val;
uint16_t Pressure_ADC(void);
uint8_t p_error_flag=0;

uint8_t Error_flag;



void i2c_Init(uint16_t mode);
void i2c_start(uint8_t rw_bit);
void i2c_Stop(void);
 uint32_t WF100D_datawrite(uint16_t addrs1, uint32_t data, uint16_t bytes_val);
 uint32_t WF100D_dataread(uint16_t addrs, uint16_t byte_val);
 uint16_t get_raw_adc();
 void init_pressure_sensor();
 float calculatePress(float dat);
 float calculateto_mmhg(float dat);
 uint16_t ADC_TEMP_samples[10];
 uint16_t samplings_TEMP(uint16_t ADC_value);
#define SAMPLES			10

 float alpha = 0.01; // smoothing factor between 0 (smooth) and 1 (fast)
 float filtered = 0.0;
 uint16_t read_smoothed_pressure();
 // Global variable for zero PSI calibration offset
 float zero_offset = 0.0;
 //void calibrate_zero_psi();

 calibration WF_100D_press;

 extern uint8_t edit_blink;
 extern uint16_t edit_blink_counter;

 void find_store_value();

void i2c_Init(uint16_t mode)
	{
		CLOCK_AttachClk(kFRO12M_to_FLEXCOMM5);			//Muxing the clock pulse for flexcomm 5
		SYSCON->PRESETCTRLSET[1] |= 1<<16;									//Flexcomm - 5 peripheral init
		while (0U == (SYSCON->PRESETCTRLX[1] & (1<<16)))	//Verifying initialization
	{
	}
		SYSCON->PRESETCTRLCLR[1] |= 1<<16U;									//Flexcomm - 5 peripheral clear
		while ((1<<16U) == (SYSCON->PRESETCTRLX[1] & (1<<16)))	//Verifying peripheral clearance
		{
		}

		IOCON->PIO[0][8] =  ((3 << 0)   /* FUNC: I2C function (replace with actual value) */
							| (2 << 4)  /* MODE: Pull-up resistor enabled */
							| (1 << 6)  /* SLEW: Fast mode */
							| (0 << 7)  /* INVERT: Disabled */
							| (1 << 8)  /* DIGIMODE: Digital input enabled */
							| (1 << 9));	//

		IOCON->PIO[0][9] =  ((3 << 0)   /* FUNC: I2C function (replace with actual value) */
							| (2 << 4)  /* MODE: Pull-up resistor enabled */
							| (1 << 6)  /* SLEW: Fast mode */
							| (0 << 7)  /* INVERT: Disabled */
							| (1 << 8)  /* DIGIMODE: Digital input enabled */
							| (1 << 9));

		SYSCON->AHBCLKCTRLSET[1] |= 1<<16U;									//Flexcomm - 5 AHB clock initialized
		SYSCON->PRESETCTRLSET[1] |= 1<<16U;									//Flexcomm - 5 peripheral init

		while (0u == (SYSCON->PRESETCTRLX[1] & (1<<16U)))	//Verifying initialization
		{
		}
		SYSCON->PRESETCTRLCLR[1] |= 1<<16U;									//Flexcomm - 5 peripheral clear

		while ((1<<18U) == (SYSCON->PRESETCTRLX[1] & (1<<16U)))	//Verifying peripheral clearance
		{
		}

		//3 - I2C function selected, F - USART(4th),SPI(5th),I2C(6th),I2S(7th) present, 11-8 reserved, ID - 102(reset value)
		//			FLEXCOMM4->PSELID = 0x102043U;	//If I2C only is presented means enable pselid like this
		FLEXCOMM5->PSELID = 0X03;// 0x1020F3U;					//I2C only present

		I2C5->CFG = 0x01U;

		if(mode == I2C_SPEED_400)
		{
			I2C5->CLKDIV = 0x05U;								//100 - standard mode, for fast mode means CLKDIV = 0x05U;
			I2C5->MSTTIME = 0x01U;							//100 - standard mode, for fast mode means MSTTIME = 0x01U;
		}
		else
		{
			I2C5->CLKDIV = 0x07U;								//100 - standard mode, for fast mode means CLKDIV = 0x05U;
			I2C5->MSTTIME = 0x86U;							//100 - standard mode, for fast mode means MSTTIME = 0x01U;
		}
		I2C5->TIMEOUT = 0xFFFFU;
	}


void i2c_start(int rw_bit)
{
	uint16_t hold_time = 0;
	//Waiting to enable the MSTPENDING bit to be set internally in status register then only write possible in MSTCTL register
	while((I2C5->STAT & 0x01U) == 0)
	{
		hold_time++;
		if(hold_time > 1000)
		{
			hold_time = 0;
			I2C5->MSTCTL = 0x04U;//Passing stop command before sending the start if MSTPENDING bit is not send even after waiting upto 1000 counts
			break;
		}
	}
	I2C5->MSTDAT = I2C_SLAVE_ADD | rw_bit;
	I2C5->MSTCTL = 0x02U;
	}


void i2c_Stop(void)
{
	uint16_t hold_time = 0;
	//Waiting to enable the MSTPENDING bit to be set internally in status register then only write possible in MSTCTL register
	while((I2C5->STAT & 0x01U) == 0)
	{
		hold_time++;
		if(hold_time > 1000)
		{
		  hold_time = 0;
		  break;
		}
	}
	I2C5->MSTCTL = 0x04U;


}

uint32_t WF100D_datawrite(uint16_t addrs1, uint32_t data, uint16_t bytes_val)
{

	uint32_t device_addr1 = addrs1;
	uint16_t no_of_write_byte = 3;		//+2 count is for address bytes(msb and lsb)
	uint8_t re_write_count = 0;
	uint8_t byte_count = 0, total_bytes = 0;
	//uint8_t data_byte[6] = {0, 0, 0, 0, 0, 0};
	uint8_t data_write_byte[3] = {0, 0, 0};
	uint8_t Read_Write_Error = 0;
	uint32_t hold_time = 0;

	delay_100us(10);


	if((device_addr1 >= 255) && (bytes_val > 1))
			{
		    	Read_Write_Error = 1;
			    Error_flag=1;
			}
		//    Error_flag=0;
	for(total_bytes = 0; ((total_bytes < bytes_val) && !Read_Write_Error); total_bytes++)
			{
			//For consecutive write operation device address msb and lsb also send in data_byte buffer
					data_write_byte[0] = (device_addr1>> 0) & 0xFF;
					data_write_byte[1] = (data>> 0) & 0xFF;


			i2c_start(WRITE_BIT);

			for(byte_count = 1; ((byte_count < no_of_write_byte) && !Read_Write_Error); byte_count++)
					{
						hold_time = 0;
						//Waiting to enable the MSTPENDING bit to be set internally in status register
						//				then only write possible in MSTCTL register
						while((I2C5->STAT & 0x01U) == 0)
								{
								hold_time++;
								if(hold_time > 1000)
										{
										hold_time = 0;
										break;
										}
								}
						//			PRINTF("write hold_time %d\n", hold_time);
								if(I2C5->STAT == 0x805U)	//Checks MASTER ready to transmitt or not
								{
									I2C5->MSTDAT = data_write_byte[byte_count-1];
									I2C5->MSTCTL = 0x01U;
								}
								else
								{
									i2c_Stop();
									delay_100us(50);
									i2c_Init(I2C_SPEED_100);
									delay_100us(50);
									byte_count = 0;
									re_write_count++;				//For re-starting and writing the data_bytes from the start byte
									if(re_write_count > 4)
									{
										Read_Write_Error = 1;	//After attempting 5 re-writes return no_of_write_byte as 0

								//	Error_flag=1;
									}
									Error_flag=0;
									i2c_start(WRITE_BIT);
								}

						//This 25micro seconds delay is needed for writing sequential 4 byte data without skipping the data bytes
						//			in case 24LC516 IC has no pull up resisitor in it
						//					delay25us()
					}
			i2c_Stop();
			delay_100us(100);
			if(device_addr1 < 65535)
			//	if(device_addr1 < 4294967296)

					{
				device_addr1++;
					}
			else
					{
					Read_Write_Error = 1;
					Error_flag=1;
					}
		//	Error_flag=0;
			//This 3 milli seconds delay is needed for writing continuous i2c_datawrite (data with diff eeprom address)
			//			without skipping the next i2c_datawrite becaz of MSTPENDING bit in I2C->STAT register is disabled
			//			have to be enable then only I2C->MSTCTL send start makes an effect if not it return error
	//		delay3ms();
			}
	no_of_write_byte = byte_count;//no of bytes successfully written

//	GPIO->SET[1]|=1<<15;   		//Always set the CE pin for Charging otherwise it affect the EEPROM while Self Test

//	GPIO->SET[1]|=1<<22;


	//	GPIO->CLR[1]|=1<<22;
	return no_of_write_byte;
}



uint32_t WF100D_dataread(uint16_t addrs, uint16_t byte_val)
{
	uint8_t addrs_count = 2, re_read_limit = 0;
	uint8_t Read_Write_Error = 0;
	uint8_t byte_count = 0;
	uint8_t re_write_limit = 0;	//For re-writing address byte
	uint32_t read_value = 0, hold_time = 0;
	uint8_t data_byte[4] = {0, 0, 0, 0}, addr_byte[2] = {0, 0};

//	GPIO->CLR[1]|=1<<15;
	delay_100us(10);
	//addr_byte[0] = (addrs >> 8) & 0xFF;
	addr_byte[0] = (addrs >> 0) & 0xFF;

	if((addrs >= 255) && (byte_val > 1))
			{
			Read_Write_Error = 1;
			//Error_flag=1;
			}
	//	Error_flag=0;
	i2c_start(WRITE_BIT);

	for(byte_count = 1; ((byte_count < addrs_count) && !Read_Write_Error); byte_count++)
			{
			//Waiting to enable the MSTPENDING bit to be set internally in status register
			//				then only write possible in MSTCTL register
			while((I2C5->STAT & 0x01U) == 0)
					{
					hold_time++;
					if(hold_time > 50000)
							{
							hold_time = 0;
							break;
							}
					}
			//		PRINTF("write hold_time %d\n", hold_time);
			if(I2C5->STAT == 0x805U)	//Checks MASTER ready to transmitt or not
					{
					I2C5->MSTDAT = addr_byte[byte_count-1];		//Writing address bytes as msb and lsb
					I2C5->MSTCTL = 0x01U;
					p_error_flag=0;
					}
			else
					{
					i2c_Stop();
					delay_100us(50);
					i2c_Init(I2C_SPEED_100);
					delay_100us(50);
					re_write_limit++;
					byte_count = 0;
					if(re_write_limit > 4)
							{
							Read_Write_Error = 1;
						//	Error_flag=1;
							p_error_flag=1;
							}
				//	Error_flag=0;
					i2c_start(WRITE_BIT);
					}
			}

	i2c_start(READ_BIT);
	hold_time = 0;
	for(byte_count = 1; ((byte_count < (byte_val+1)) && !Read_Write_Error); byte_count++)
			{
			//Waiting to enable the MSTPENDING bit to be set internally in status register
			//then only write possible in MSTCTL register
			while((I2C5->STAT & 0x01U) == 0)
					{
					hold_time++;
					if(hold_time > 50000)
							{
							hold_time = 0;
							break;
							}
					}
			//		PRINTF("write hold_time %d\n", hold_time);
			if(I2C5->STAT == 0x803U)	//Checks MASTER ready to receive or not
					{
						data_byte[byte_count-1] = I2C5->MSTDAT;
						I2C5->MSTCTL = 0x01U;

					}
			else
					{
					i2c_Stop();
					delay_100us(10);
					delay_100us(50);
					i2c_Init(I2C_SPEED_100);
					delay_100us(50);
					if(re_read_limit > 4)
							{
								Read_Write_Error = 1;
								Error_flag=1;

							}
				//	Error_flag=0;
					re_read_limit++;
					byte_count = 0;
					//Re-send start condition with read bit if master is other than pending and receive status
					i2c_start(READ_BIT);
					}
			}
	i2c_Stop();
	read_value = 0;

	//(((byte_val-1)-byte_count)*8) - logic is for shifting data_byte values and retun as a complete no of  bytes readed
	//				here (bytes_val - 1) - is for 0 to 3(if 4 bytes) - no. of bytes - 1
	//				(- byte_count) - is for getting 0 when writing msb as first byte
	//				* 8 means left shifting 8 bytes from actual byte value
	for(byte_count = 0; byte_count < byte_val; byte_count++)
			{
			read_value = read_value + ((uint32_t)data_byte[byte_count]<<(((byte_val-1)-byte_count)*8));
			//		PRINTF("0x%2x\t", data_byte[byte_count]);
			}
	//	PRINTF("\r\n\r\n");



	return read_value;
	}

void init_pressure_sensor()
{
	uint32_t sample;

	i2c_Init(I2C_SPEED_100);
	delay_ms(1);
   // WF100D_datawrite(0x30,0x0B,1); // continue o/p
	 WF100D_datawrite(0x30,0x2B,1);  // o/p for 125 ms
    delay_ms(1);
    while ((WF100D_dataread(0x02, 1) & 0x01) == 0)
	 {
		 delay_ms(10);  // Wait 10ms before checking again
		 sample++;
		 if(sample >10)
		 {
			 break;
		 }
	 }
    WF100D_dataread(0X06,3);
}

uint16_t get_raw_adc()
{
	 uint32_t sample=0;
	 static uint32_t temp=0;
	 //static uint16_t count;
	// delay_ms(1);
	 	//i2c_Init(I2C_SPEED_100);
	 	      // delay_ms(1);
	          WF100D_datawrite(0x30,0x2B,1);
	         // delay_ms(1);
	    	 sample=WF100D_dataread(0x02,1);

	    	 if (  (sample & 0x01) == (0x1)  )
			 {
					temp = WF100D_dataread(0X06,3);
					temp = (temp & 0x7FFFFF);
					temp =  temp/1000;
					//count = (uint16_t)calculateto_mmhg((float)temp);
			 }

  return temp;
}
void find_store_value()
{
       uint16_t screen_adc=0;
       uint8_t temp=0;

 while(temp < 200)
	 {
	   screen_adc=  get_raw_adc();



		 delay_ms(10);  // Wait 10ms before checking again

		 temp++;

		 if(temp >200)
		 {
			 break;
		 }
	 }

	if(screen_adc>2000)
	{
		store_val=screen_adc-2000;
	}
	else
	{
		store_val=8388-(2000-screen_adc);
	}

}

float calculateto_mmhg(float current_adc)
{
	float Press_Data;  //unit = kpa
	float min=(float)WF_100D_press.calib_mmhg_adc[0];
	float max=(float)WF_100D_press.calib_mmhg_adc[1]; //127

	float range =max-min;

	float one_mmhg=range/((float)WF_100D_press.edited_pressure[1]);

	Press_Data=(current_adc-min)/one_mmhg;

	if(Press_Data<0)
	{
		Press_Data=Press_Data*(-1.0);
	}
   return Press_Data;
}

uint16_t getpressure()
{
	return (uint16_t)calculateto_mmhg(Pressure_ADC());
}



uint16_t Pressure_ADC(void)
{
	static uint16_t strain_adc_temp=0;
	static uint16_t strain_adc=0;


	strain_adc_temp = get_raw_adc();//Strain_Data_Read();
	strain_adc=strain_adc_temp;

		if(strain_adc<store_val)
			{
				strain_adc= strain_adc+(8388-store_val);
			}
		else
			{
				strain_adc=strain_adc-store_val;
			}

     //sampling fn added strain_adc=Load_cell_samplings(strain_adc,5);
	//	print_time(strain_adc,4,0,0,7);
		return strain_adc;
}
float calculatePress(float dat)
{
    float fDat;
	float Press_Data;  //unit = kpa
	//dat=6388607.0;

	if (dat > 8388608.0)
	{
		fDat = (dat - 16777216.0) / 8388608.0f;
	}
	else
	{
		fDat = dat / 8388608.0f;
	}

	Press_Data = 250.0 * fDat + 28.0;

	if(Press_Data<0)
	{
		Press_Data = Press_Data*(-1);
	}

   return Press_Data;
}



/*
 ********************************************************
   Function Name : int read_smoothed_pressure()
   Description   : Applies exponential smoothing to the raw
                   pressure readings to eliminate spikes and
                   noise. The smoothing factor alpha determines
                   the balance between responsiveness and stability.
   Input         : None (internally calls get_raw_adc())
   Output        : int filtered_pressure (smoothed pressure value)
 ********************************************************
 */

uint16_t read_smoothed_pressure()
{
	uint16_t raw = getpressure();//samplings_TEMP(get_raw_adc());
	//uint16_t raw = get_raw_adc();
	filtered = (alpha * (float)raw) + ((1.0f - alpha) * filtered);
	//delay_ms(1);
    return (uint16_t)filtered;
}

/*
 ********************************************************
   Function Name : uint16_t samplings_TEMP()
   Description   : In this function it takes the sample of temperature and avoid error values
   Input         : uint16_t ADC_value
   Output        : uint16_t Average_TEMP;
 ********************************************************
 */
uint16_t samplings_TEMP(uint16_t ADC_value)
{
			//	uint16_t resultant_voltage	=	0;
				uint16_t loop_count	 =	0;
				uint16_t Average_TEMP =	0;
				static uint16_t sample_count	=	0;
				uint16_t	TEMP_samples_reset	=	0;


				if(sample_count	<	SAMPLES)
						{


						if(sample_count == 0)
								{
								for(loop_count = 0; loop_count < SAMPLES; loop_count++)
										{
										ADC_TEMP_samples[loop_count] = ADC_value;
										}

								sample_count = SAMPLES-1;
								}

						else
								{
								ADC_TEMP_samples[sample_count]	= ADC_value;
								}






						if(sample_count	>=	1)
								{
								if(ADC_TEMP_samples[sample_count]>=ADC_TEMP_samples[sample_count-1])
										{
										if((ADC_TEMP_samples[sample_count]	-	ADC_TEMP_samples[sample_count-1])>100)
												{
												TEMP_samples_reset	=	1;
												}
										}
								else
										{
										if((ADC_TEMP_samples[sample_count-1]	-	ADC_TEMP_samples[sample_count])>100)
												{
												TEMP_samples_reset	=	1;
												}
										}
								}
						sample_count++;

						if(TEMP_samples_reset	==	1)
								{
								for(loop_count	=	0; loop_count < SAMPLES; loop_count++)
										{
										ADC_TEMP_samples[loop_count]	=	0;
										}
								sample_count				=	0;
								TEMP_samples_reset	=	0;
								}
						}


				if(sample_count	>= SAMPLES)
						{

						for(loop_count	=	0; loop_count < SAMPLES; loop_count++)
								{
								Average_TEMP	+=	ADC_TEMP_samples[loop_count];
								}

						Average_TEMP	/=	SAMPLES;


						for(loop_count	=	1; loop_count < SAMPLES; loop_count++)
								{
								ADC_TEMP_samples[loop_count-1]	=	ADC_TEMP_samples[loop_count];
								}

						ADC_TEMP_samples[SAMPLES-1]	=	0;
						sample_count	=	SAMPLES-1;
						}

				return Average_TEMP;
}

void calibration::run()
{
    initialization();
    zero_mmhg_calibration_step();
    mmhg_calibration_step(120);
    dummy_screen();
}



void calibration::zero_mmhg_calibration_step()
{
	loop=1;
	stage=0;
	print_time(1,2,0,0,11);
	find_store_value();
	while(loop)
	{
		live_adc =Pressure_ADC();
		print_number(live_adc,4,0,0,1);
		handle_keys();
	}
}

void calibration::mmhg_calibration_step(uint16_t target_pressure)
{
	loop=1;
	stage=1;
	print_time(2,2,0,0,11);

		sol_arr[1] = 1;
		solei_config();
	while(loop)
	{
		live_adc =Pressure_ADC();
	    print_number(live_adc,4,0,0,1);
		handle_keys();
	}

}
void calibration::dummy_screen()
{
	    loop=1;
	    stage=2;
	    print_time(3,2,0,0,11);
	    PRESSURE_ON();
		while(loop)
		{
			live_pressure =getpressure();
		    print_number(live_pressure,3,0,0,1);

			handle_keys();
		}
}

void calibration::initialization()
{
	loop=true;
	stage=0;
	PRESSURE_OFF();
	print_string(1,"      ");
	//SLASH_ON()
	//print_string(4,"  0");
	print_string(7,"CALb");
}
void calibration::auto_press_genrate(uint16_t target_pressure)
{
	    if(!wait_time && (live_pressure>=target_pressure) &&  !edit_flag)
	    {
	    	DRV_8411_off();
	        edit_flag=1;
	    }
}

void calibration::handle_keys()
{
	 switch (KEY.value)
		{
			//case 'u':
			case PRESS_DOWN_KEY:
				//edit_flag=1;

				beep(1);
				 while(KEY.value);
				break;
			//case 'd':
			case PRESS_UP_KEY:

				//edit_flag=1;
				if(edit_flag)
				beep(1);
				 while(KEY.value);
				break;
			//case 'e':
			case CLEAR_KEY:
				///editSubSetting();
				//factory_display_flag=true;
				 while(KEY.value);
				break;
			//case 'q':
			case MUTE_KEY:
				//std::cout << "Exiting service menu.\n";
				loop=0;
				beep(1);
				 while(KEY.value);
				//return;
			//default:
			//	std::cout << "Invalid key! Use [u/d/e/q]\n";
				break;
			case START_STOP_KEY:
							PRESSURE_OFF();
							 if(stage==0||stage==1)
								 {
								   calib_mmhg_adc[stage]=live_adc;

								   if(stage==1)
									 {
										 beep(1);delay_ms(80);beep(5);
										 delay_ms(500);
										 edit_pressure(edited_pressure[stage]);
									 }
								 }
								beep(1);
								print_string(1,"done  ");
								delay_ms(500);
								loop=0;

								while(KEY.value);
								print_string(1, "     ");

								break;
		}

}
void calibration::edit_pressure(uint16_t &number)
        {
        	uint8_t loop=true;
        	uint8_t pos=0;

    		uint16_t temp_number=number;

        	uint8_t digit[4]={0,0,0};

        	print_time(temp_number,3, 0, 0, 4);

			digit[0] = temp_number % 10;     //123-3
			temp_number = temp_number / 10;  //12

			digit[1] = temp_number % 10;     //12 - 2
			temp_number = temp_number / 10;  //1

			digit[2] = temp_number % 10;     //

			temp_number=number;
			beep(1);
			print_string(1,"      ");
        	while(loop)
        	{

//				power_status();
//				if(!device_on_flag)break;
//				myBattery.updateStatus();

        		if(edit_blink)
    			   {
        			 print_string(3+(3-pos),"-");
    			   }
    			   else
    				{
    				   print_time(temp_number,3, 0, 0, 4);
    				}

        		switch (KEY.value)
					{
						//case 'u':
						case VOL_UP_KEY:

							 if(pos<2)pos++;

							 print_string(3+(3-pos),"-");
							 beep(1);
							 while(KEY.value);
							 edit_blink_counter=0;
							 print_time(temp_number,3, 0, 0, 4);
							 break;

						//case 'd':
						case VOL_DOWN_KEY:
							if(pos)pos--;

							print_string(3+(3-pos),"-");
							beep(1);
							while(KEY.value);
							edit_blink_counter=0;
							print_time(temp_number,3, 0, 0, 4);
							break;

						case PRESS_UP_KEY:

								if (digit[pos] < 9)
								{
									 digit[pos]++;
								}
								else
								{
									 digit[pos]=0;
								}
							temp_number = (digit[2] * 100)+(digit[1] * 10) + digit[0];

							beep(1);
							while (KEY.value);
							edit_blink_counter = 1001;
							break;

						case PRESS_DOWN_KEY:

								if (digit[pos] > 0)
								{
									digit[pos]--;
								}
								else
								{
									digit[pos]=9;
								}

								temp_number = (digit[2] * 100)+(digit[1] * 10) + digit[0];

							beep(1);

							while (KEY.value);
							edit_blink_counter = 1001;
							break;


						//case 'e':
						case CLEAR_KEY:

							 while(KEY.value);
							break;
						//case 'q':
						case MUTE_KEY:
							loop=0;
							beep(1);
							while(KEY.value);
							break;

						case START_STOP_KEY:
						{
							number = temp_number;

							//COLON_OFF();
							print_string(1,"done  ");
							beep(5);
							delay_ms(500);



							beep(1);
							loop=0;
						}
						while(KEY.value);
						break;
					}
        	}
}
