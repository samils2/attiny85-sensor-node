
#include <avr/io.h>

#define LED_PIN   PB0          /* must be a PWM pin: PB0, PB1 or PB4 */

static void adc_init(void)
{
    /* VCC as reference (REFS2:0 = 000), left-adjust result (ADLAR)
     * so the top 8 bits sit in ADCH, channel ADC3 (PB3). */
    ADMUX = (1 << ADLAR) | (1 << MUX1) | (1 << MUX0);

    /* Disable the digital input buffer on PB3 to cut power and noise. */
    DIDR0 = (1 << ADC3D);

    /* Enable the ADC; prescaler /8 -> 1 MHz / 8 = 125 kHz
     * (the ADC needs 50-200 kHz for full resolution). */
    ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0);
}

static uint8_t adc_read8(void)
{
    ADCSRA |= (1 << ADSC);             /* start a conversion */
    while (ADCSRA & (1 << ADSC)) { }   /* wait until it finishes */
    return ADCH;                       /* 8-bit result, 0-255 */
}

static void pwm_init(void)
{
    DDRB |= (1 << LED_PIN);            /* LED pin as output */

    /* Timer0 fast PWM (WGM01:0 = 11), non-inverting on OC0A.
     * No prescaler: 1 MHz / 256 = ~3.9 kHz, too fast to see flicker. */
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS00);
    OCR0A  = 0;                        /* start with the LED off */
}

int main(void)
{
    adc_init();
    pwm_init();

    for (;;) {
        OCR0A = adc_read8();           /* pot position -> duty cycle */
    }
}
