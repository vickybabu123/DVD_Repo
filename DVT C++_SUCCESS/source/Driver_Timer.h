
#define MR0_VALUE 	       96000		//96000       // 1500000    /* 1 milli Sec */
#define MR1_VALUE 	       calculateCyclesFromSeconds(0.0001);// 40000//40000//417 microseconds       // 150000     /* 1 milli Sec */
#define MR2_VALUE 		   2880//2880//1920         // 4500       //30micro second timer
#define MR3_VALUE 		   9600// 0.1 ms     // 15000	     //100micro second timer
//96000  1 milli
//duty cycle
 //2880// 60 micro
//960 20 micro
//480// 10 micro /*0.000005*/
#define BUZZER_PIN	IOCON->PIO[1][6]         // pwm buzzer pin
#define WARN_SOUND(on,off,dura)     		 {if(1) {soundontime=on; soundofftime=off; soundduration=dura;}}

#define delay_100us(micro)       	{micro_time_delay= micro; while(micro_time_delay);}
#define delay_ms(milli)        		{milli_time_delay=milli; while(milli_time_delay);}
#define delay_secs(secs)      		{secs_time_delay=secs; while(secs_time_delay);}
#define delay_mc(x)        		    {micro_time_delay=x; while(micro_time_delay);}


void Timer0_Init(void);
void Timer1_Init(void);
void Timer2_Init(void);
void Timer3_Init(void);
extern "C" void Timer_disable(void);

extern "C" void CTIMER0_IRQHandler(void);
extern "C" void CTIMER1_IRQHandler(void);
extern "C" void CTIMER2_IRQHandler(void);
extern "C" void CTIMER3_IRQHandler(void);


extern volatile uint16_t milli_time_delay;
extern volatile uint16_t micro_time_delay;
extern volatile uint8_t on_count;

//extern uint8_t run_stop;
extern uint16_t longpress;
extern uint16_t longedpress;
extern uint16_t lpress;
extern uint16_t lpress;



