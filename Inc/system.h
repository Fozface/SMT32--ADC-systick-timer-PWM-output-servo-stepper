#ifndef SYSTEM_H
#define SYSTEM_H
#include "stm32f0xx.h"
#include <stdint.h>
#include <stdbool.h>



uint32_t system_core_clock(void);
void EXTI_Init(void);

bool get_button_state(void);

#endif

