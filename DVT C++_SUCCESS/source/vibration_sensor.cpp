#include "LPC55S16.h"
#include "vibration_sensor.h"


VibrationSensor vibSensor;  // Define the object here


VibrationSensor::VibrationSensor()
    : vr_count(0), vibrated(false)
{
}

void VibrationSensor::init()
{
    IOCON->PIO[0][pin] = 0x100;      // DIGIMODE = 1
    GPIO->DIR[0] &= ~(1 << pin);       // Configure as input
}

bool VibrationSensor::isVibrated()
{
    if ((GPIO->PIN[0] & (1 << pin)) == 0)  // If LOW (vibration detected)
    {
    	if(!vibr_milli)
    	{
			vr_count++;
			if (vr_count > VIBRATION_THRESHOLD)
			{
				vibrated = true;
			}
			vibr_milli=1;
    	}
    }
    else
    {
        vr_count = 0;
        //vibrated = false;
    }
    vibrated = false; /// sense error
    return vibrated;
}
bool VibrationSensor::is_lowVibrated()
{
	if ((GPIO->PIN[0] & (1 << pin)) == 0)  // If LOW (vibration detected)
	    {
		   vibrated = true;
	    }

	    return vibrated;
}
