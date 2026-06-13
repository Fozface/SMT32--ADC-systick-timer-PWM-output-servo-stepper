#ifndef _SERVO_H_
#define _SERVO_H_
#include "stm32f0xx.h"
#include <stdint.h>

/*
for servo control, connect the PWM pin to the signal pin of the servo, and use the functions defined in this header to control the servo position 
and speed based on the ADC input. The servo_direct_position_control function maps the raw ADC value to a corresponding pulse width for direct position control,
while the servo_4_speed_control function discretizes the ADC input into 5 states (CW Fast, CW Slow, Dead Zone, CCW Slow, CCW Fast) and adjusts the pulse width accordingly to hold 
the servo in place based on the ADC input. The adc_4_speed_digitize function reads the raw ADC value and converts it to a discrete value representing one of the 5 states for speed control.
there is also a servo_write_angle function that allows you to write a specific angle to the servo, mapping the angle (0-180) to the corresponding pulse width (500-2500 microseconds) for typical 
servo control.Finally, the servo_velocity_control function allows you to control the servo speed based on the velocity calculated from the ADC input, 
where the velocity is mapped to a pulse width that adjusts the servo speed accordingly.
*/


// this function takes the users raw ADC value and sets the servo pulse width accordingly, mapping the ADC range (0-4095) to the typical servo pulse width range (500-2500 microseconds).
void servo_direct_position_control_CH1(uint32_t);

/* this function will read the ADC value and adjust the pulse width
accordingly to hold the servo in place based on the ADC input that has been digitized/discretized */
void servo_4_speed_control(void);

/*this fuction reads the ADC and converts it to a discrete value representing one of 5 states: CW Fast, CW Slow, Dead Zone, CCW Slow, CCW Fast.
This can be used for simple speed control of the servo based on the ADC input.*/
uint8_t adc_4_speed_digitize(void);

// function to write a specific angle to the servo, mapping the angle (0-180) to the corresponding pulse width (500-2500 microseconds) for typical servo control.
void servo_write_angle(float);

// function to control the servo speed based on the velocity calculated from the ADC input, where the velocity is mapped to a pulse width that adjusts the servo speed accordingly.
void servo_velocity_control(void);

#endif