#include "time.h"



static volatile uint32_t g_tick = 0;


void time_init(void)
{
// Configure SysTick for 1 msecond delay
    SysTick->LOAD = (SystemCoreClock/1000 - 1); // Assuming 8 MHz clock
    SysTick->VAL = 0;         // Clear current value
    NVIC_SetPriority (SysTick_IRQn, (1UL << __NVIC_PRIO_BITS) - 1UL);
    SysTick->CTRL =
        SysTick_CTRL_ENABLE_Msk |
        SysTick_CTRL_TICKINT_Msk |
        SysTick_CTRL_CLKSOURCE_Msk;

    

    // 3. Configure SysTick for 1ms tick
    //SysTick_Config(SystemCoreClock / 1000); // this function does the same thing as the code above but is more portable and easier to read, but it is not used here to show how to configure the SysTick timer manually.

    g_tick = 0;
}

uint32_t time_now_ms(void)
{
    return g_tick;
}

bool time_elapsed(uint32_t start, uint32_t delay)
{
    return (uint32_t)(g_tick - start) >= delay;
}

void SysTick_Handler(void)
{
    g_tick++;

}