#include "stm32f0xx.h"
#include <stdint.h>
#include <math.h>

#include "servo.h"
#include "adc.h"
#include "pwm.h"

uint32_t ADC_Input = 0;
uint32_t servo_PWM_Output = 0;
uint32_t Servo_Pulse = 0;
int32_t pulse_width = 1500;  // Default to neutral position
uint16_t slow_increment = 5;  // Adjust this value to control the speed of slow movement
uint16_t fast_increment = 40; // Adjust this value to control the speed of fast movement
float position = 90; // Start at neutral position (90 degrees)
float servo_velocity = 0;
float dt = 0.01f; // 10 ms time step

// this function takes the users ADC value and sets the servo pulse width accordingly, mapping the ADC range (0-4095) to the typical servo pulse width range (500-2500 microseconds).
void servo_direct_position_control_CH1(uint32_t ADC_User_Value)
{
    
    Servo_Pulse = ((ADC_User_Value * (2500 - 500)) / 4095) + 500; // Map to 500-2500 microseconds

    PWM_SetPulseWidth_CH1(Servo_Pulse);
}

/* this function will read the ADC value and adjust the pulse width
accordingly to hold the servo in place based on the ADC input that has been digitized/discretized */
void servo_4_speed_control(void)
{
    switch (adc_4_speed_digitize())
    {
    case 0:
        // CW Fast
        pulse_width += fast_increment;
        break;
    case 1:
        // CW Slow
        pulse_width += slow_increment;
        break;
    case 2:
        // Dead Zone
        // Do nothing
        break;
    case 3:
        // CCW Slow
        pulse_width -= slow_increment;
        break;
    case 4:
        // CCW Fast
        pulse_width -= fast_increment;
        break;
    default:
        // Invalid state, do nothing
        break;
    }
    // Constrain pulse width to valid range for servo
    if (pulse_width > 2500)
        pulse_width = 2500; // Max pulse width
    if (pulse_width < 500)
        pulse_width = 500; // Min pulse width

    PWM_SetPulseWidth_CH1(pulse_width);
}

/*this fuction reads the ADC and converts it to a discrete value representing one of 5 states: CW Fast, CW Slow, Dead Zone, CCW Slow, CCW Fast.
This can be used for simple speed control of the servo based on the ADC input.*/
uint8_t adc_4_speed_digitize(void)
{
    uint32_t adc_value = read_adc_raw();

    if (adc_value < 975)
    {
        return 0; // CW Fast
    }
    else if (adc_value < 1920)
    {
        return 1; // CW Slow
    }
    else if (adc_value < 2150 && adc_value > 1920)
    {
        return 2; // Dead Zone
    }
    else if (adc_value < 3100)
    {
        return 3; // CCW Slow
    }
    else if (adc_value <= 4095)
    {
        return 4; // CCW Fast
    }

    return 2; // Default to Dead Zone if out of range
}

// function to write a specific angle to the servo, mapping the angle (0-180) to the corresponding pulse width (500-2500 microseconds) for typical servo control.
void servo_write_angle(float angle)
{
    // Map angle (0-180) to pulse width (500-2500 microseconds)
    int pulse_width = ((angle / 180.0f) * (2500 - 500)) + 500;
    PWM_SetPulseWidth_CH1(pulse_width);
}


// function to control the servo speed based on the velocity calculated from the ADC input, where the velocity is mapped to a pulse width that adjusts the servo speed accordingly.
void servo_velocity_control(void)
{
#define MAX_SPEED 300.0f // Adjust this value to control the maximum speed of the servo 100 degrees per second for example

    float ADC_Value = read_adc_raw();                  //<! this will read the ADC value and map it to a duty cycle percentage (0-100)
    float adc_scaled = ((ADC_Value - 2048) / 2048.0f); // Scale to -1.0 to 1.0

    // deadzone
    if (fabsf(adc_scaled) < 0.05f)
        adc_scaled = 0;
    adc_scaled = adc_scaled * adc_scaled * adc_scaled; // Apply cubic scaling for finer control at low speeds

    // velocity style control
    servo_velocity = adc_scaled * MAX_SPEED; // Scale to max speed
    position += servo_velocity * dt;

    // limits
    if (position < 0)
        position = 0;
    if (position > 180)
        position = 180;

    servo_write_angle((float)position);
}

