#ifndef _TIME_H_
#define _TIME_H_

#include "stm32f0xx.h"
#include <stdint.h>
#include <stdbool.h>

void time_init(void);
uint32_t time_now_ms(void);
bool time_elapsed(uint32_t start, uint32_t delay);



#endif