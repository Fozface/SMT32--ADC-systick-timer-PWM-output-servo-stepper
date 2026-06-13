#include "stepper.h"



float velocity = 0;

void stepper_control(void)
{
#define MAX_STEP_FREQUENCY 6000.0f // Max step frequency in Hz

    float ADC_Value = read_adc_raw();                  //<! this will read the ADC value and map it to a duty cycle percentage (0-100)
    float adc_scaled = ((ADC_Value - 2048) / 2048.0f); // Scale to -1.0 to 1.0
    if (adc_scaled < 0)
    {
        GPIOF->ODR |= 1 << 0;
    }
    else
    {
        GPIOF->ODR &= ~(1 << 0);
    }

    if (fabsf(adc_scaled) < 0.05f)
        adc_scaled = 0;
    adc_scaled = adc_scaled * adc_scaled * adc_scaled; // Apply cubic scaling for finer control at low speeds

    velocity = adc_scaled * MAX_STEP_FREQUENCY; // Scale to max step frequency

    TIM14->ARR = ((fabsf(velocity) != 0) ? (1000000 / fabsf(velocity)) : 0); // Set ARR based on desired step frequency (convert to microseconds)
    TIM14->CCR1 = TIM14->ARR / 2;                                            // 50% duty cycle for step pulse
}