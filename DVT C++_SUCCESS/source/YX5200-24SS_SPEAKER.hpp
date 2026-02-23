/*
 * YX5200-24SS_SPEAKER.hpp
 *
 *  Created on: 18-Sep-2025
 *      Author: Software4
 */

#ifndef YX5200_24SS_SPEAKER_HPP_
#define YX5200_24SS_SPEAKER_HPP_


/**
 * FunMusicBox.h - LPC55S16 + YX5200 Music Player Header
 * Fun and interactive music controller with LED effects
 */

#ifndef FUN_MUSIC_BOX_H
#define FUN_MUSIC_BOX_H

#include "pin_mux.h"
#include "board.h"
//#include "fsl_debug_console.h"
//#include "fsl_usart.h"

#include <stdio.h>
#include <stdbool.h>
#include "fsl_power.h"
#include"UART.h"
#include "core_cm33.h"
//#include "Color.h"
//#include "Driver_SPI.h"
//#include "TFT_Commands.h"
//#include "Shapes.h"
//#include "TFT_String.h"
#include "Driver_Timer.h"

// ==================== YX5200 Command Definitions ====================
#define CMD_NEXT        0x01
#define CMD_PREV        0x02
#define CMD_PLAY_TRACK  0x03
#define CMD_VOL_UP      0x04
#define CMD_VOL_DOWN    0x05
#define CMD_SET_VOL     0x06
#define CMD_PLAY_PAUSE  0x0E
#define CMD_STOP        0x16

// ==================== Hardware Pin Definitions ====================
#define LED_RED_PORT    0
#define LED_RED_PIN     1
#define LED_GREEN_PORT  0
#define LED_GREEN_PIN   2
#define LED_BLUE_PORT   0
#define LED_BLUE_PIN    3

// ==================== Global Variables ====================
extern volatile uint8_t currentVolume;
extern volatile uint8_t currentTrack;
extern volatile bool isPlaying;

// ==================== Track Names Array ====================
extern const char* trackNames[];

// ==================== Function Prototypes ====================

// Initialization Functions
void initUART(void);
void initLEDs(void);

// Core YX5200 Control Functions
void sendCommand(uint8_t cmd, uint8_t data1, uint8_t data2);
void playTrack(uint8_t track);
void setVolume(uint8_t volume);
void playPause(void);
void nextTrack(void);
void stopPlayback(void);
void volumeUp(void);
void volumeDown(void);

// Fun Effects & Features
void playRandomTrack(void);
void volumeSweep(void);
void lightShow(void);
void panicMode(void);
void discoMode(uint8_t duration_seconds);
void fadeOutStop(void);
void playSequence(const uint8_t* tracks, uint8_t count);

// Utility Functions
void printTrackInfo(uint8_t track);
void printHelpMenu(void);
uint8_t getRandomTrack(void);
bool isTrackValid(uint8_t track);

// LED Control Functions
void setLEDRed(void);
void setLEDGreen(void);
void setLEDBlue(void);
void setLEDYellow(void);
void setLEDPurple(void);
void setLEDCyan(void);
void setLEDWhite(void);
void setLEDOff(void);
void blinkLED(uint8_t color, uint8_t times, uint16_t delay_ms);

// Delay Function (implement in .cpp)
//void delay_ms(uint32_t milliseconds);

// ==================== Command Constants ====================
typedef enum {
    CMD_RANDOM_TRACK = 1,
    CMD_VOLUME_SWEEP,
    CMD_PANIC_MODE,
    CMD_NEXT_TRACK,
    CMD_PLAY_PAUSE_TOGGLE,
    CMD_DISCO_MODE,
    CMD_FADE_OUT,
    CMD_HELP
} UserCommand;

// ==================== Error Codes ====================
typedef enum {
    MUSIC_BOX_OK = 0,
    ERROR_INVALID_TRACK,
    ERROR_VOLUME_OUT_OF_RANGE,
    ERROR_UART_COMMUNICATION
} MusicBoxError;

#endif // FUN_MUSIC_BOX_H


#endif /* YX5200_24SS_SPEAKER_HPP_ */
