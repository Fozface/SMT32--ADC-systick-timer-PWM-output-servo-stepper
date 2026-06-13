#include "stm32f0xx.h"
#include <stdint.h>
#include "gpio.h"

void GPIO_Init(void)
{
    // ----- GPIOA -----

    RCC->AHBENR |= RCC_AHBENR_GPIOAEN; // Enable GPIOA clock

    // PA4 -> AF4 (TIM14)
    GPIOA->MODER &= ~(3U << (4 * 2));
    GPIOA->MODER |= (2U << (4 * 2));

    GPIOA->AFR[0] &= ~(0xFU << (4 * 4));
    GPIOA->AFR[0] |= (4U << (4 * 4)); //
    GPIOA->PUPDR &= ~(3U << (4 * 2));

    // clears input mode for PA10, and sets to input mode, the second part is redundant as the reset state for those bits is 00.
    GPIOA->MODER &= ~GPIO_MODER_MODER10;

    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR10;
    GPIOA->PUPDR |= GPIO_PUPDR_PUPDR10_0; // pull-up
    // or GPIOA->PUPDR |=  (1U << (10 * 2));

    GPIOA->MODER &= ~GPIO_MODER_MODER5;         // clear mode for PA5
    GPIOA->MODER |= GPIO_MODER_MODER5_0;        // set PA5 to general purpose output mode
    GPIOA->OTYPER &= ~GPIO_OTYPER_OT_5;         // reset state is push-pull, but good practice to set it explicitly
    GPIOA->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR5;  // clear speed for PA5
    GPIOA->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR5_0; // set to low speed
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR5;         // clear pull-up/pull-down for PA5
    GPIOA->PUPDR |= GPIO_PUPDR_PUPDR5_1;        // set to pull-down

    // PA6 -> AF5 (TIM16)
    GPIOA->MODER &= ~(3U << (6 * 2));
    GPIOA->MODER |= (2U << (6 * 2));

    GPIOA->AFR[0] &= ~(0xFU << (6 * 4));
    GPIOA->AFR[0] |= (5U << (6 * 4));

    GPIOA->PUPDR &= ~(3U << (6 * 2));

    //GPIOA->MODER |= (1U << (6 * 2));// Set PA6 to general purpose output mode


    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    RCC->AHBENR |= RCC_AHBENR_GPIOFEN;

    // PB1 -> Output
    GPIOB->MODER &= ~(3U << (1 * 2));
    GPIOB->MODER |= (1U << (1 * 2));

    // PF0 -> Output
    GPIOF->MODER &= ~(3U);
    GPIOF->MODER |= (1U);
    GPIOF->BSRR = (1U << (0 + 16)); // Set PF0 low to start

    // ADC inputs
    //  set PA1 as analog input
    GPIOA->MODER |= (3 << (1 * 2)); // Set PA1 to analog mode not required, when setting ADC this is implied, but good practice to set it to analog mode.
    // set PA2 as analog input
    GPIOA->MODER |= (3 << (2 * 2)); // Set PA2 to analog mode not required, when setting ADC this is implied, but good practice to set it to analog mode.
    GPIOA->PUPDR &= ~(3U << (2 * 2));
}
