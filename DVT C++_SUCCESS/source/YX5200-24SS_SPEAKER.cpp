/*
 * YX5200-24SS_SPEAKER.cpp
 *
 *  Created on: 18-Sep-2025
 *      Author: Software4
 */

/**
 * FunMusicBox.cpp - LPC55S16 + YX5200 Music Player
 * Features: Random tracks, volume effects, LED feedback, and interactive commands!
 * By: Your Name Here
 */

#include "YX5200-24SS_SPEAKER.hpp"  // For random functions

void speaker_run(void);

// YX5200 Command Definitions
#define CMD_NEXT 0x01
#define CMD_PREV 0x02
#define CMD_PLAY_TRACK 0x03
#define CMD_VOL_UP 0x04
#define CMD_VOL_DOWN 0x05
#define CMD_SET_VOL 0x06
#define CMD_PLAY_PAUSE 0x0E
#define CMD_STOP 0x16

// LED Definitions (adjust pins according to your board)
#define LED_RED_PORT 0
#define LED_RED_PIN 1
#define LED_GREEN_PORT 0
#define LED_GREEN_PIN 2
#define LED_BLUE_PORT 0
#define LED_BLUE_PIN 3

// Global Variables
volatile uint8_t currentVolume = 15;
volatile uint8_t currentTrack = 1;
volatile bool isPlaying = false;


void uart_string_tran(USART_Type *base,const char *str);
void txdata_transferd(USART_Type *base, char data);

// Fun track names for serial output (add your own!)
const char* trackNames[] = {
    "Silence", "Dance Beat", "Epic Adventure", "Chill Vibes",
    "8-bit Game", "Space Journey", "Funky Bass", "Mystery Theme",
    "Victory Fanfare", "Sad Melody", "Robot March", "Secret Track"
};

// Function Prototypes
void initUART(void);
void initLEDs(void);
void sendCommand(uint8_t cmd, uint8_t data1, uint8_t data2);
void playRandomTrack(void);
void volumeSweep(void);
void lightShow(void);
void panicMode(void);
void printTrackInfo(uint8_t track);

// YX5200 Command Functions
void playTrack(uint8_t track) {
    sendCommand(CMD_PLAY_TRACK, 0x00, track);
    currentTrack = track;
    isPlaying = true;
    printTrackInfo(track);
}

void setVolume(uint8_t volume) {
    if(volume > 30) volume = 30;
    sendCommand(CMD_SET_VOL, 0x00, volume);
    currentVolume = volume;
    //PRINTF("Volume set to: %d/30\r\n", volume);
}

void playPause() {
    sendCommand(CMD_PLAY_PAUSE, 0x00, 0x00);
    isPlaying = !isPlaying;
    //PRINTF(isPlaying ? "Playing! 🎵\r\n" : "Paused ⏸️\r\n");
}

void nextTrack()
{
    sendCommand(CMD_NEXT, 0x00, 0x00);
    currentTrack = (currentTrack % 12) + 1; // Assume 12 tracks
    isPlaying = true;
    printTrackInfo(currentTrack);
}

// Fun Effects Functions
void playRandomTrack(void)
{
    uint8_t randomTrack = (rand() % 11) + 1; // 1-11 (skip silence)
    playTrack(randomTrack);
    lightShow();
}

void volumeSweep(void) {
    //PRINTF("Volume sweep! 🔉➡️🔊\r\n");
    for(uint8_t vol = 5; vol <= 25; vol += 5) {
        setVolume(vol);
        lightShow();
        delay_ms(300);
    }
    for(uint8_t vol = 25; vol >= 5; vol -= 5) {
        setVolume(vol);
        lightShow();
        delay_ms(300);
    }
}

void lightShow(void) {
    // Fun LED patterns
//    GPIO_PinWrite(LED_RED_PORT, LED_RED_PIN, 1);
//    GPIO_PinWrite(LED_GREEN_PORT, LED_GREEN_PIN, 0);
//    GPIO_PinWrite(LED_BLUE_PORT, LED_BLUE_PIN, 0);
//    delay_ms(100);
//
//    GPIO_PinWrite(LED_RED_PORT, LED_RED_PIN, 0);
//    GPIO_PinWrite(LED_GREEN_PORT, LED_GREEN_PIN, 1);
//    GPIO_PinWrite(LED_BLUE_PORT, LED_BLUE_PIN, 0);
//    delay_ms(100);
//
//    GPIO_PinWrite(LED_RED_PORT, LED_RED_PIN, 0);
//    GPIO_PinWrite(LED_GREEN_PORT, LED_GREEN_PIN, 0);
//    GPIO_PinWrite(LED_BLUE_PORT, LED_BLUE_PIN, 1);
//    delay_ms(100);
//
//    // Turn off all LEDs
//    GPIO_PinWrite(LED_RED_PORT, LED_RED_PIN, 0);
//    GPIO_PinWrite(LED_GREEN_PORT, LED_GREEN_PIN, 0);
//    GPIO_PinWrite(LED_BLUE_PORT, LED_BLUE_PIN, 0);
}

void panicMode(void)
{
//    //PRINTF("PANIC MODE ACTIVATED! 😱\r\n");
//    for(int i = 0; i < 10; i++) {
//        playTrack((i % 3) + 1);
//        setVolume(25 + (i % 5));
//        GPIO_PinWrite(LED_RED_PORT, LED_RED_PIN, 1);
//        delay_ms(50);
//        GPIO_PinWrite(LED_RED_PORT, LED_RED_PIN, 0);
//        delay_ms(50);
//    }
//    setVolume(15);
    //PRINTF("Panic over! 😅\r\n");
}

void printTrackInfo(uint8_t track) {
    //PRINTF("Now Playing: Track %d - ", track);
    if(track < sizeof(trackNames)/sizeof(trackNames[0])) {
        //PRINTF("%s", trackNames[track]);
    }
    //PRINTF(" 🎶\r\n");
}



void initUART(void)
{
	uint16_t baudrate_Bps=9600;

	uint16_t osrval=0;

	uint32_t brgval=0;

	uint16_t RX_enable=0;

		    CLOCK_AttachClk(kFRO12M_to_FLEXCOMM3);
	//	    CLOCK_AttachClk(kFRO12M_to_FLEXCOMM0);

		    SYSCON->AHBCLKCTRLSET[1]|= 1<<14;
		   	SYSCON->PRESETCTRLSET[1]|= 1<<14;

	//	   	SYSCON->AHBCLKCTRLSET[1]|= 1<<11;
	//	   	SYSCON->PRESETCTRLSET[1]|= 1<<11;
	//	   	             /* wait until it reads 0b1 */
		   		 while (0u == (SYSCON->PRESETCTRLX[1] & (1<<14)))
		   			{
		   			}

		   	SYSCON->PRESETCTRLCLR[1]|= 1<<14;
		   		 /* wait until it reads 0b0 */
		   		 while ((1<<18) == (SYSCON->PRESETCTRLX[1] & (1<<14)))
		   			 {
		   			 }
		   		 SYSCON->AHBCLKCTRLSET[0]|= (1<<13); //kCLOCK_Iocon
		   			 // PIN FUNCTION - 1  --   Digital input enabled
		   			 IOCON->PIO[0][2]=0X111; // FC7_RXD_SDA_MOSI_DAT
		   			 IOCON->PIO[0][3]=0X111; // FC7_TXD_SCL_MISO_WS
		   			 SYSCON->AHBCLKCTRLCLR[0]|= (1<<13);    //kCLOCK_Iocon

	//		 while (0u == (SYSCON->PRESETCTRLX[1] & (1<<11)))
	//	   			{
	//	   			}
	//
	//	   	SYSCON->PRESETCTRLCLR[1]|= 1<<11;
		   		 /* wait until it reads 0b0 */
	//	   		 while ((1<<11) == (SYSCON->PRESETCTRLX[1] & (1<<11)))
	//	   			 {
	//	   			 }
		   		FLEXCOMM3->PSELID|= 0x11;
		   		USART3->FIFOCFG   = 0x03;
		   		USART3->CFG       = 0x04;
		   		//USART3->CFG      |= (1<<0);
		   		USART3->FIFOTRIG = 0X1U;

				if(baudrate_Bps==9600)
				{
					osrval=9;
					brgval=124;
				}
				else if(baudrate_Bps==115200)
				{
				    osrval=12;
				    brgval=7;
				}
				else if(baudrate_Bps==57600)
				{
					osrval=15;
					brgval=12;
				}
				else if(baudrate_Bps==4800)
				{
					osrval=9;
					brgval=249;
				}
				USART3->OSR = osrval;//12
				USART3->BRG =brgval;//7

			if(RX_enable==1)
			{

			 USART3->INTENSET     = 0x00;
			 USART3->FIFOINTENSET = 0x08;
			 NVIC_SetPriority(FLEXCOMM3_IRQn,1);
			 NVIC_EnableIRQ(FLEXCOMM3_IRQn);
			}
			USART3->CFG |=1<<0;

}

// ==================== Your Custom UART Functions ====================
void txdata_transferd(USART_Type *base, char data)
{
    while (0U == (base->FIFOSTAT & (1<<4)))
    {
        // Wait for TX ready
    }

    base->FIFOWR = data;

    while (!((1<<3) == (base->STAT & (1<<3))))
    {
        // Wait for transmission complete
    }
}

void uart_string_tran(USART_Type *base, const char *str) {
    while(*str != '\0') {
        txdata_transferd(base, *str++);
    }
}

// ==================== Adapted YX5200 Command Function ====================
void sendCommand(uint8_t cmd, uint8_t data1, uint8_t data2)
{
    uint8_t packet[8] = {0x7E, 0xFF, 0x06, cmd, data1, data2, 0xEF};
    packet[5] = -(packet[1] + packet[2] + packet[3] + packet[4]);

    // Replace LPUART_WriteBlocking with your custom function
    uart_string_tran(USART3, (const char*)packet);
}

// ==================== Optional: Byte-by-byte version ====================
void sendCommandByteByByte(uint8_t cmd, uint8_t data1, uint8_t data2) {
    uint8_t packet[8] = {0x7E, 0xFF,0x06, cmd, 0x00, data1, data2, 0xEF};
   // packet[5] = -(packet[1] + packet[2] + packet[3] + packet[4]);

    // Send each byte individually using your tx function
    for(int i = 0; i < 8; i++) {
        txdata_transferd(USART3, packet[i]);
    }
}
void initLEDs(void) {
//    gpio_pin_config_t led_config = {kGPIO_DigitalOutput, 0};
//    GPIO_PinInit(LED_RED_PORT, LED_RED_PIN, &led_config);
//    GPIO_PinInit(LED_GREEN_PORT, LED_GREEN_PIN, &led_config);
//    GPIO_PinInit(LED_BLUE_PORT, LED_BLUE_PIN, &led_config);
}

// Main Application
void speaker_run(void)
{
    // Initialize hardware
    initUART();

//    while(1)
//    {
//    	  uart_string_tran(USART3, "a");
////    	  for(unsigned int count=0;count<20000;count++)
////    	  	{
////
////    	  	}
//    }
   // initLEDs();
//    BOARD_InitDebugConsole();

    //PRINTF("\r\n=== Fun Music Box Started! ===\r\n");
    //PRINTF("Commands: \r\n");
    //PRINTF("1 - Play Random Track\r\n");
    //PRINTF("2 - Volume Sweep\r\n");
    //PRINTF("3 - Panic Mode!\r\n");
    //PRINTF("4 - Next Track\r\n");
    //PRINTF("5 - Play/Pause\r\n");
    //PRINTF("=======================\r\n");

    // Start with a fun track
//    playTrack(1); // Start with "Epic Adventure"
//    setVolume(30);

    sendCommandByteByByte(0x06, 0x00, 30); // volume

    for(unsigned int count=0;count<2000;count++)
        	  	{

        	  	}

    sendCommandByteByByte(0x16, 0x00, 0x00);

    for(unsigned int count=0;count<2000;count++)
           	  	{

           	  	}


    sendCommandByteByByte(0x03, 0x00, 1);     // Play track once

    for(unsigned int count=0;count<2000;count++)
           	  	{

           	  	}


    while(1)
    {
//        // Check for serial commands (simplified)
//        if(1)
//        {
//            switch(1)
//            {
//                case 1: playRandomTrack(); break;
//                case 2: volumeSweep(); break;
//                case 3: panicMode(); break;
//                case 4: nextTrack(); break;
//                case 5: playPause(); break;
//                //default: //PRINTF("Invalid command! ❌\r\n");
//            }
//        }
//        delay_ms(10000);
    }
}


