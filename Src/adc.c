#include "stm32f0xx.h"
#include <stdint.h>
#include "adc.h"

volatile uint16_t ADC_Value = 0;
volatile uint32_t PWM_Output;
uint8_t adc_percent = 0;
int ADC_read_ch1 = 0;
int ADC_read_ch2 = 0;
int *ADC_read_ch1_ptr = &ADC_read_ch1;
int *ADC_read_ch2_ptr = &ADC_read_ch2;

void ADC_start_clock(void)
{
    // Enable ADC clock
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
}

void ADC_set_channels(ADC_Channels channels)
{
    switch (channels)
    {
    case ADC_CHANNEL_1:
        ADC1->CHSELR = (1 << 1); // Select channel 1 (PA1)
        break;
    case ADC_CHANNEL_2:
        ADC1->CHSELR = (1 << 2); // Select channel 2 (PA2)
        break;
    case ADC_CHANNEL_BOTH:
        ADC1->CHSELR = (1 << 2) | (1 << 1); // Select both channels
        break;
    default:
        // Invalid channel selection, handle as needed
        break;
    }
}

void ADC_Init(void)
{

    // Configure ADC parameters (e.g., resolution, sampling time)
    ADC1->CFGR1 = 0;                              // Default configuration
    ADC1->CFGR1 |= ADC_CFGR1_WAIT;                // Wait for conversion to complete before starting a new one
    ADC1->CFGR2 = (0b00 << ADC_CFGR2_CKMODE_Pos); // ADC clock = ADCCLK
    ADC1->SMPR |= ADC_SMPR_SMP_0;                 // Sampling time of 7.5 cycles for all channels
    ADC1->CFGR1 |= ADC_CFGR1_SCANDIR;             // scan direction up ch1 -> ch2
    // Select channel 1 and 2 (PA1 and PA2) for conversion
    ADC1->CHSELR = (1 << 2) | (1 << 1);
    // ADC1->CHSELR = (1 << 1);

    ADC1->CR |= ADC_CR_ADCAL; // Start calibration
    while (ADC1->CR & ADC_CR_ADCAL)
    {
        // Wait for calibration to complete
    }

    // Enable ADC
    ADC1->CR |= ADC_CR_ADEN;

    while (!(ADC1->ISR & ADC_ISR_ADRDY))
    {
        // Wait until ADC is ready
    }
}

// I need to read both channels, so I will read them sequentially, first start conversion for channel 1, wait for it to complete, read the value, then start conversion for channel 2,
// wait for it to complete, and read the value. This is a simple approach that allows me to read both channels without needing to set up more complex multi-channel scanning or DMA.
// reading the DR clears the EOC flag
//  enable scan, wait for conversion, read raw ADC value without mapping or processing.
uint32_t read_adc_raw(void)
{
    ADC1->CR |= ADC_CR_ADSTART;
    while (!(ADC1->ISR & ADC_ISR_EOC))
    {
        // Wait for conversion to complete
    }

    // reading the data register will clear the EOC flag, so we can read the value directly without needing to clear the flag manually.
    return ADC1->DR; // Return the raw ADC value (0-4095 for 12-bit resolution)
}

// i think this will take 2 addresses as arguments, one for each channel, and it will read the ADC values for both channels sequentially and store them in memory at the addresses.
// adc has wait enabled, so the next conversion will not start until the current one is read.
void read_adc_raw_2ch(int *ch1_value, int *ch2_value)
{
    ADC1->CR |= ADC_CR_ADSTART;

    while ((ADC1->ISR & ADC_ISR_EOC) == 0) /* Wait end of conversion */
    {
    }

    // reading the data register will clear the EOC flag, so we can read the value directly without needing to clear the flag manually.
    *ch1_value = ADC1->DR; // ADC_read_ch1 should now contain the raw ADC value for channel 1 (PA1)

    while ((ADC1->ISR & ADC_ISR_EOC) == 0) /* Wait end of conversion */
    {
    }
    // reading the data register will clear the EOC flag, so we can read the value directly without needing to clear the flag manually.
    *ch2_value = ADC1->DR; // ADC_read_ch2 should now contain the raw ADC value for channel 2 (PA2)

    // reading the data register will clear the EOC flag, so we can read the value directly without needing to clear the flag manually.

    // CONT = 0 and DISCEN = 0 so we dont need to stop
    //  ADC1->CR |= ADC_CR_ADSTP;

    // while (ADC1->CR & ADC_CR_ADSTP)
    // {
    //     // wait until stop completes
    // }
}

// simply read the adc and return duty cycle, adc is scaled from 0 - 4095 to 0 - 100
uint32_t read_adc_as_percent(void)
{
    ADC_Value = read_adc_raw();

    adc_percent = (ADC_Value * 100) / 4095;

    return adc_percent;
}