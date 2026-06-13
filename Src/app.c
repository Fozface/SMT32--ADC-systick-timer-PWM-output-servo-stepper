#include "stm32f0xx.h"
#include <stdint.h>
#include <math.h>

#include "app.h"

#include "gpio.h"
#include "adc.h"
#include "system.h"
#include "time.h"
#include "pwm.h"
#include "servo.h"
#include "stepper.h"

// add ADC filtering/averaging/smoothing,

void app_init(void)
{

    time_init();
    
    GPIO_Init();
    
    PWM_Init();

    ADC_start_clock();
    ADC_set_channels(ADC_CHANNEL_BOTH);
    ADC_Init();
}

uint32_t last_led = 0;
uint32_t last_10ms = 0;
char control_mode = 0;
int read_adc_ch1 = 0;
int read_adc_ch2 = 0;

int Servo_Pulse_test = 0;
int Servo_Pulse_test2 = 0;

void app_run(void)
{

    EXTI_Init();

    while (1)
    {
        uint32_t now = time_now_ms();
        // 1 second task
        if (time_elapsed(last_led, 1000))
        {
            last_led = now;

            GPIOB->ODR ^= (1 << 1); // toggle LED used as heartbeat
        }

        // 10 ms task
        if (time_elapsed(last_10ms, 10))
        {
            last_10ms = now;

            read_adc_raw_2ch(&read_adc_ch1, &read_adc_ch2);

            servo_direct_position_control_CH1(read_adc_ch1);
            Servo_Pulse_test2 = ((read_adc_ch2 * (2500 - 500)) / 4095) + 500; // Map to 500-2500 microseconds

            
            //this is setting the pulse width for the second, it is a register write because i didnt implement a function to set the pulse width for the second timer, but it is doing the same thing as the PWM_SetPulseWidth function but for TIM16 instead of TIM14.
            TIM16->CCR1 = Servo_Pulse_test2;
            //GPIOA->ODR ^= (1 << 6); // toggle PA6
            
            
            // control_mode = get_button_state(); // read button state to determine control mode
            // switch (control_mode)
            // {
            // case 0:
            //     servo_velocity_control();
            //     break;
            // case 1:
            //     servo_direct_position_control();
            //     break;
            // default:
            //     // Invalid state, do nothing
            //     break;
            // }



            
            // stepper_control(); //<! this will read the ADC value and adjust the stepper motor speed accordingly based on the ADC input
        }
    }
}
