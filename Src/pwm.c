

#include "pwm.h"

void PWM_Init(void)
{

    // ----- TIM14 channel 1 -----

    // Enable TIM14 clock
    RCC->APB1ENR |= RCC_APB1ENR_TIM14EN;

    // ----- PWM Mode Configuration -----

    // Set channel 1 as output
    TIM14->CCMR1 &= ~TIM_CCMR1_CC1S;

    // PWM mode 1
    TIM14->CCMR1 |= TIM_CCMR1_OC1M_1 |
                    TIM_CCMR1_OC1M_2;

    // Enable preload register
    TIM14->CCMR1 |= TIM_CCMR1_OC1PE;

    // ----- Timer Configuration -----

    // 8 MHz / 8 = 1 MHz timer clock
    TIM14->PSC = 7U;

    // 20 ms period (50 Hz)
    TIM14->ARR = 20000U - 1U;

    // Default 50% duty cycle
    TIM14->CCR1 = 10000U;

    // ----- TIM16 channel 1    -----

    // Enable TIM16 clock
    RCC->APB2ENR |= RCC_APB2ENR_TIM16EN;

    // ----- PWM Mode Configuration -----

    // Set channel 1 as output
    TIM16->CCMR1 &= ~TIM_CCMR1_CC1S;

    // PWM mode 1
    TIM16->CCMR1 |= TIM_CCMR1_OC1M_1 |
                    TIM_CCMR1_OC1M_2;

    // Enable preload register
    TIM16->CCMR1 |= TIM_CCMR1_OC1PE;

    // ----- Timer Configuration -----

    // 8 MHz / 8 = 1 MHz timer clock
    TIM16->PSC = 7U;

    // 20 ms period (50 Hz)
    TIM16->ARR = 20000U - 1U;

    // Default 50% duty cycle
    TIM16->CCR1 = 10000U;

    // ----- Apply Configuration -----
    // Main output enable for advanced timers like TIM16
    TIM16->BDTR |= TIM_BDTR_MOE;
    // Force update event to load registers
    TIM16->EGR |= TIM_EGR_UG;

    // Enable channel 1 output
    TIM16->CCER |= TIM_CCER_CC1E;

    // Enable timer
    TIM16->CR1 |= TIM_CR1_CEN;

    // Force update event to load registers
    TIM14->EGR |= TIM_EGR_UG;

    // Enable channel 1 output
    TIM14->CCER |= TIM_CCER_CC1E;

    // Enable timer
    TIM14->CR1 |= TIM_CR1_CEN;
}

void PWM_SetDutyCycle(uint8_t duty_cycle)
{
    if (duty_cycle > 100)
        duty_cycle = 100;

    TIM14->CCR1 = (duty_cycle * TIM14->ARR) / 100;
}

void PWM_SetPulseWidth_CH1(uint16_t pulse_width)
{
    TIM14->CCR1 = pulse_width; // pulse_width in microseconds, should be between 1000 and 2000 for typical servo motors
}
