#define F_CPU 3333333UL
#include <xc.h>
#include <util/delay.h>

void adc_init() {
    PORTA.DIRCLR = PIN1_bm;
    ADC0.CTRLA = ADC_RESSEL_10BIT_gc | ADC_ENABLE_bm;
    ADC0.CTRLB = 0;
    ADC0.CTRLC = ADC_REFSEL_VDDREF_gc | ADC_PRESC_DIV64_gc;
    ADC0.MUXPOS = ADC_MUXPOS_AIN1_gc;
    _delay_ms(10);
}

uint16_t adc_read() {
    _delay_us(50);
    ADC0.COMMAND = 0x01;
    while (!(ADC0.INTFLAGS & ADC_RESRDY_bm));
    uint16_t result = ADC0.RES;
    ADC0.INTFLAGS = ADC_RESRDY_bm;
    return result;
}

void pwm_init(){
    PORTB.DIRSET = PIN0_bm;
    TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_SINGLESLOPE_gc | TCA_SINGLE_CMP0EN_bm;
    TCA0.SINGLE.PER = 1000;
    TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV8_gc | TCA_SINGLE_ENABLE_bm;
    TCA0.SINGLE.CMP0BUF = 0;
}

int main(void) {
    adc_init();
    pwm_init();
    
    while (1) {

         uint16_t adc_val = adc_read();

    TCA0.SINGLE.CMP0BUF =
        ((uint32_t)adc_val * TCA0.SINGLE.PER) / 1023;
    }
}
