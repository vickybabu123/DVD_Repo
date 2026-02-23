/*
 * Inflation.h
 *
 *  Created on: 06-May-2025
 *      Author: Software4
 */

#define PRESSURE_ON_THRESHOLD   (home.TCF_pressure[home.sel_GARM]-10)  // Turn on below this
#define PRESSURE_OFF_THRESHOLD  (home.TCF_pressure[home.sel_GARM]+5)      // Turn off at or above this

  ////////////// NORMAL MODE  UNIFORM //////////////////////

#define UNIFORM_RIGHT_GARM_INFLATE()     {sol_arr[0] = 1;R_RGB_GREEN_ON();}
#define UNIFORM_RIGHT_GARM_DEFLATE()     {sol_arr[0] = 0;R_RGB_GREEN_OFF();}

#define UNIFORM_LEFT_GARM_INFLATE()    {sol_arr[1] =1; L_RGB_GREEN_ON();}
#define UNIFORM_LEFT_GARM_DEFLATE()    {sol_arr[1] =0; L_RGB_GREEN_OFF();}

  ////////////// SINGLE MODE  UNIFORM //////////////////////

#define SINGLE_UNIFORM_RIGHT_GARM_INFLATE()     {sol_arr[0] = 1;  R_RGB_GREEN_ON();R_RGB_BLUE_ON();}
#define SINGLE_UNIFORM_RIGHT_GARM_DEFLATE()     {sol_arr[0] = 0;  R_RGB_GREEN_OFF();R_RGB_BLUE_OFF();}

#define SINGLE_UNIFORM_LEFT_GARM_INFLATE()    {sol_arr[1] =1;  L_RGB_GREEN_ON();L_RGB_BLUE_ON();}
#define SINGLE_UNIFORM_LEFT_GARM_DEFLATE()    {sol_arr[1] =0;  L_RGB_GREEN_OFF();L_RGB_BLUE_OFF();}



  ////////////// NORMAL MODE  SEQ //////////////////////
#define SEQ_RIGHT_GARM_LOW_INFLATE()              {sol_arr[0]=1; sol_arr[1]=0; sol_arr[2]=0; R_RGB_GREEN_ON();}
#define SEQ_RIGHT_GARM_LOW_MID_INFLATE()          {sol_arr[0]=1; sol_arr[1]=1; sol_arr[2]=0; R_RGB_GREEN_ON();}
#define SEQ_RIGHT_GARM_LOW_MID_UPPER_INFLATE()    {sol_arr[0]=1; sol_arr[1]=1; sol_arr[2]=1; R_RGB_GREEN_ON();}

#define SEQ_RIGHT_GARM_DEFLATE()        {sol_arr[0]=0; sol_arr[1]=0; sol_arr[2]=0; R_RGB_GREEN_OFF()}

#define SEQ_LEFT_GARM_LOW_INFLATE()              {sol_arr[3]=1; sol_arr[4]=0; sol_arr[5]=0; L_RGB_GREEN_ON();}
#define SEQ_LEFT_GARM_LOW_MID_INFLATE()          {sol_arr[3]=1; sol_arr[4]=1; sol_arr[5]=0; L_RGB_GREEN_ON();}
#define SEQ_LEFT_GARM_LOW_MID_UPPER_INFLATE()    {sol_arr[3]=1; sol_arr[4]=1; sol_arr[5]=1; L_RGB_GREEN_ON();}

#define SEQ_LEFT_GARM_DEFLATE()        {sol_arr[3]=0; sol_arr[4]=0; sol_arr[5]=0; L_RGB_GREEN_OFF();}

  ////////////// SINGLE MODE SEQ //////////////////////

#define SINGLE_SEQ_RIGHT_GARM_LOW_INFLATE()              {sol_arr[0]=1; sol_arr[1]=0; sol_arr[2]=0; R_RGB_BLUE_ON();}
#define SINGLE_SEQ_RIGHT_GARM_LOW_MID_INFLATE()          {sol_arr[0]=1; sol_arr[1]=1; sol_arr[2]=0; R_RGB_BLUE_ON();}
#define SINGLE_SEQ_RIGHT_GARM_LOW_MID_UPPER_INFLATE()    {sol_arr[0]=1; sol_arr[1]=1; sol_arr[2]=1; R_RGB_BLUE_ON();}

#define SINGLE_SEQ_RIGHT_GARM_DEFLATE()        {sol_arr[0]=0; sol_arr[1]=0; sol_arr[2]=0; R_RGB_BLUE_OFF()}

#define SINGLE_SEQ_LEFT_GARM_LOW_INFLATE()              {sol_arr[3]=1; sol_arr[4]=0; sol_arr[5]=0; L_RGB_BLUE_ON();}
#define SINGLE_SEQ_LEFT_GARM_LOW_MID_INFLATE()          {sol_arr[3]=1; sol_arr[4]=1; sol_arr[5]=0; L_RGB_BLUE_ON();}
#define SINGLE_SEQ_LEFT_GARM_LOW_MID_UPPER_INFLATE()    {sol_arr[3]=1; sol_arr[4]=1; sol_arr[5]=1; L_RGB_BLUE_ON();}

#define SINGLE_SEQ_LEFT_GARM_DEFLATE()        {sol_arr[3]=0; sol_arr[4]=0; sol_arr[5]=0; L_RGB_BLUE_OFF();}

extern void Runtime_Tasks();

extern uint16_t blink_control;



/*************************************************************************************
1. Class        : TimeParts
2. Purpose      : Represents time as a breakdown into hours, minutes, and seconds.
                  Useful for converting total seconds into human-readable time format.
3. Usage        : Instantiate with total seconds to get hours, minutes, and seconds.
*************************************************************************************/
class TimeParts
{                           // ✳️ Class — Encapsulation of time conversion logic
public:
    unsigned int hours;     // ✳️ Hours component of the total time
    unsigned int minutes;   // ✳️ Minutes component of the total time
    unsigned int seconds;   // ✳️ Seconds component of the total time

    /*********************************************************************************
    1. Function     : TimeParts(long totalSeconds)
    2. Purpose      : Constructor that initializes the time breakdown from total seconds.
    3. Input        : totalSeconds - Total time in seconds
    4. Output       : Initializes hours, minutes, and seconds members accordingly
    *********************************************************************************/
    TimeParts(long totalSeconds)          // ✳️ Constructor — Initializes object from total seconds
    {
        hours   = totalSeconds / 3600;
        minutes = (totalSeconds % 3600) / 60;
        seconds = totalSeconds % 60;
    }
};


// Main class to manage and display time-related behavior
class TimeDisplay
{    // ✳️ Class — Encapsulation of display behavior
public:
	uint32_t el_sec_counter = 0;     // Elapsed time in seconds
    unsigned long target_time = 0;        // Target time in minutes
    long remaining_time = 0;              // Remaining time in seconds
    //int inflation_counter = 0;                     // Counter for UI logic (toggling)
    uint16_t com_blk = 0;                 // Flag to control colon blink

    // Constructor — initializes all members to zero
       TimeDisplay()
           : el_sec_counter(0),
             target_time(0),
             remaining_time(0),
             com_blk(0)
    {

    }
    void disp_function();            // ✳️ Public method — Interface for displaying time
    void elaps_time();
private:
                      // ✳️ Private method — Logic for elapsed time
    void remain_time();                   // ✳️ Private method — Logic for remaining time
};



/************************************************************************************
 * Class        : TherapyRuntimeManager
 * Inherits     : TimeParts, TimeDisplay
 * Purpose      : Main therapy runtime control logic combining time and display.
 ************************************************************************************/

class TherapyRuntimeManager : public TimeParts ,public TimeDisplay
{
public:

	TherapyRuntimeManager()
	    : TimeParts(0), TimeDisplay(),
		remain_flag(0),
		therapy_flag(false),
		therapy_neutralise(0),
		run_state(false),
		blink_control(0),
		warn_beep_count(0),
		inflation_counter(0),
		rest_sec(0),
		al_led_dly(0),
		left_gar_rejected(false),
		right_gar_rejected(false),
		motor_on(false),
		motor_is_on(false),
		loop(1),
		live_pressure(0)
	{
	    // constructor body empty
	}

    void Tasks();  // Main task handler

    uint8_t remain_flag;
    bool therapy_flag; // handler 1 sec
    uint8_t therapy_neutralise;
    bool run_state ;
    uint16_t blink_control;
    uint16_t warn_beep_count;
    uint8_t inflation_counter;
    uint8_t rest_sec;
    uint8_t al_led_dly;
    bool left_gar_rejected;
    bool right_gar_rejected;
    uint16_t target_pressure;
    uint16_t edited_pressure;
    uint8_t is_right_leg;

    // Voltage control variables
        uint8_t current_voltage;
        uint8_t previous_voltage;
        uint8_t v_prev_cycle;
        uint8_t v_current_cycle;
        bool is_target_reached;
        bool low_pressure_flag;
        bool voltage_error;

        uint8_t prev_cycle;
        uint8_t current_cycle;

public:
    void initializeTherapy();
    void finalizeTherapy();
    void single_mode_uniform_therapy_loop();
    void normal_mode_uniform_therapy_loop();
    void single_mode_sequen_therapy_loop();
    void normal_mode_sequen_therapy_loop();

    void voltage_finding(uint8_t inflation_counter);

    void updateDisplay();
    void manageMotor(uint16_t pressure);
    void handleKeys();
    void exhaust_Solenoid(uint16_t pressure);

    void near_target_warning();


    bool motor_on;
    bool motor_is_on;


    uint8_t loop;
    uint16_t live_pressure;

};

extern TherapyRuntimeManager  Runtime;

extern uint16_t det_dis_dly;

