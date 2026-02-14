/*
 * File: main.c
 * Project: PWM with ADC Control (ATtiny1614)
 * Author: Chaminda
 *
 * Description:
 * This project reads an analog voltage from PA1 (AIN1)
 * and controls PWM duty cycle using TCA0.
 *
 * - MCU: ATtiny1614
 * - ADC resolution: 10-bit (0–1023)
 * - PWM Mode: Single Slope
 * - PWM Output: TCA0 CMP0 (PA0)
 *
 * IMPORTANT:
 * PA0 is the UPDI programming pin.
 * Use PA2 (CMP2) instead if you want a safer PWM pin.
 */

#define F_CPU 3333333UL   // Internal oscillator frequency
#include <xc.h>
#include <util/delay.h>

/* ----------------------------------------------------------
   ADC INITIALIZATION
   ----------------------------------------------------------
   Configures ADC0:
   - 10-bit resolution
   - VDD as reference
   - Prescaler /64
   - Input channel: AIN1 (PA1)
---------------------------------------------------------- */
void adc_init()
{
    PORTA.DIRCLR = PIN1_bm;   // PA1 as input (Analog input)

    ADC0.CTRLA = ADC_RESSEL_10BIT_gc | ADC_ENABLE_bm;  // 10-bit, enable ADC
    ADC0.CTRLB = 0;                                    // Default settings
    ADC0.CTRLC = ADC_REFSEL_VDDREF_gc | ADC_PRESC_DIV64_gc;

    ADC0.MUXPOS = ADC_MUXPOS_AIN1_gc;  // Select AIN1 (PA1)

    _delay_ms(10);  // Allow reference voltage to stabilize
}

/* ----------------------------------------------------------
   ADC READ FUNCTION
   ----------------------------------------------------------
   Starts conversion and waits for completion.
   Returns 10-bit result (0–1023).
---------------------------------------------------------- */
uint16_t adc_read()
{
    _delay_us(50);                 // Small sampling delay

    ADC0.COMMAND = ADC_STCONV_bm;  // Start conversion

    while (!(ADC0.INTFLAGS & ADC_RESRDY_bm));  // Wait for result

    uint16_t result = ADC0.RES;    // Read result

    ADC0.INTFLAGS = ADC_RESRDY_bm; // Clear result flag

    return result;
}

/* ----------------------------------------------------------
   PWM INITIALIZATION (TCA0)
   ----------------------------------------------------------
   - Mode: Single slope PWM
   - Output: CMP0 (PA0)
   - Period: 1000 counts
   - Prescaler: DIV8
---------------------------------------------------------- */
void pwm_init()
{
    PORTA.DIRSET = PIN0_bm;  // PA0 as output (CMP0 output)

    TCA0.SINGLE.CTRLB =
        TCA_SINGLE_WGMODE_SINGLESLOPE_gc |
        TCA_SINGLE_CMP0EN_bm;   // Enable CMP0 output

    TCA0.SINGLE.PER = 1000;     // PWM period (defines resolution)

    TCA0.SINGLE.CTRLA =
        TCA_SINGLE_CLKSEL_DIV8_gc |  // Clock prescaler
        TCA_SINGLE_ENABLE_bm;        // Enable TCA0

    TCA0.SINGLE.CMP0BUF = 0;    // Start with 0% duty cycle
}

/* ----------------------------------------------------------
   MAIN FUNCTION
---------------------------------------------------------- */
int main(void)
{
    adc_init();   // Initialize ADC
    pwm_init();   // Initialize PWM

    while (1)
    {
        uint16_t adc_val = adc_read();  // Read ADC (0–1023)

        // Scale ADC value to PWM range (0–PER)
        TCA0.SINGLE.CMP0BUF =
            ((uint32_t)adc_val * TCA0.SINGLE.PER) / 1023;
    }
}
