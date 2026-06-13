#ifndef _PWM_H_
#define _PWM_H_

#include "stm32f0xx.h"
#include <stdint.h>

void PWM_Init(void);
void PWM_SetDutyCycle(uint8_t);
void PWM_SetPulseWidth_CH1(uint16_t);

#endif