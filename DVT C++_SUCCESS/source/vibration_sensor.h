/*
 * vibration_sensor.h
 *
 *  Created on: 28-Apr-2025
 *      Author: Software4
 */

#define VIBRATION_THRESHOLD  5

class VibrationSensor
{
	private:
    static constexpr uint32_t pin = 15; // Pin number for the vibration sensor
    int vr_count;      // Count the number of vibration events

public:

    VibrationSensor();   // Constructor
    bool vibrated;     // Status flag indicating if vibration has been detected
    void init();         // Initialize the sensor
    bool isVibrated();   // Check if vibration has occurred
    int vibr_milli;      // Count the number of vibration events
    bool is_lowVibrated();

};

// Declare extern VibrationSensor object for use in other files
extern VibrationSensor vibSensor;



