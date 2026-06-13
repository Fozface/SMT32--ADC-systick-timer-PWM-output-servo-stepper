#include "system.h"


volatile uint8_t button_state;




uint32_t system_core_clock(void)
{
    return SystemCoreClock;
}

void EXTI_Init(void)
{

    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN; // enable clock for SYSCFG
    SYSCFG->EXTICR[2] &= ~SYSCFG_EXTICR3_EXTI10; // clear old bits
    SYSCFG->EXTICR[2] |= SYSCFG_EXTICR3_EXTI10_PA; // external interupt configured on PA10
    EXTI->IMR |= EXTI_IMR_IM10; // interrupt 15 line is masked
    
    //the following sets the interrupt to be on the rising or falling edge, only one is needed, but you can have both.
    EXTI->RTSR |= EXTI_RTSR_TR10; //rising trigger on line 15 enabled
    //EXTI->FTSR |= EXTI_FTSR_FT15; // falling trigger on line 15 is enabled  
    
    
    NVIC_EnableIRQ(EXTI4_15_IRQn);//enables interrupt line 4 - 15
    NVIC_SetPriority(EXTI4_15_IRQn,0);//set priority to 0 Highest?


}

void EXTI4_15_IRQHandler(void){

    //this will read the bit of the pending register, read it to determine what channel triggered the interrupt 
    if (EXTI->PR & EXTI_PR_PR10)
    {
        GPIOA->ODR ^= (1 << 5); // toggle PA5

        button_state = !button_state;// toggle flag

        EXTI->PR = EXTI_PR_PR10;  // clear interrupt flag
    }
        
}

bool get_button_state(void)
{

    if (button_state)
    {
        return true;
    }
    return false;
}