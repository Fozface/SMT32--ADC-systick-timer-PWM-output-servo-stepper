#ifndef _ADC_H_
#define _ADC_H_


void ADC_start_clock(void);
void ADC_Init(void);



uint32_t read_adc_raw(void);
uint32_t read_adc_as_percent(void);
void read_adc_raw_2ch(int * ch1_value, int *ch2_value);


typedef enum {
    ADC_CHANNEL_1 = 0,
    ADC_CHANNEL_2 = 1,
    ADC_CHANNEL_BOTH = 2
} ADC_Channels;


void ADC_set_channels(ADC_Channels channels);

#endif