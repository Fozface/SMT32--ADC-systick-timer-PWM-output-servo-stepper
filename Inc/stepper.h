#ifndef _STEPPER_H_
#define _STEPPER_H_

#include "stm32f0xx.h"
#include <stdint.h>
#include <math.h>
#include "adc.h"
#include "pwm.h"

/*
for stepper motor control, connect the PWM pin to the step pin of the stepper driver, and use a GPIO pin to control the direction pin of the stepper driver. 
The stepper_control function reads the ADC value, scales it to a range of -1.0 to 1.0, applies a deadzone and cubic scaling for finer control at low speeds,
and then sets the timer's ARR (Auto-Reload Register) to control the step frequency based on the desired velocity. The direction pin is set based on the sign of the scaled ADC value.
*/

void stepper_control(void);



#endif