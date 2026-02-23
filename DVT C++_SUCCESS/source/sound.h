/*
 * sound.h
 *
 *  Created on: 02-Feb-2024
 *      Author: SoftwareRND
 */

#ifndef SOUND_H_
#define SOUND_H_

#define PERIOD 60000

extern void buzzer_pwm();
extern void pwm_sta(uint32_t period,uint32_t duty_cycle);
extern void alarm_sound_tone();
extern void beep_sound();
extern void long_beep_sound();
extern void buzzer_pwm_stop();
extern void Power_off_beep_sound();
extern void beep(uint8_t count);

typedef struct alarm_SOUND
{
	uint32_t period;
	uint8_t on_off;
	uint16_t sound_cnt;
	uint16_t count;

}ALM;

extern ALM alarm_sound;
extern uint16_t mute_count;
extern uint8_t G_sound_level;
extern uint8_t G_sound_light;
extern uint32_t sound_level[7];
#endif /* SOUND_H_ */
