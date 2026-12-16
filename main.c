#ifndef F_CPU
#define F_CPU 1000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>

#define LED_PIN       PB0      /* any free I/O pin works for blinking */
#define MIN_DELAY_MS  50       /* fastest half-period */
#define MS_PER_STEP   4        /* 255 steps * 4 ms + 50 ms = ~1070 ms */

static void adc_init(void)
{
    /* VCC as reference, left-adjust result (ADLAR) so the top
     * 8 bits sit in ADCH, channel ADC3 (PB3). */
    ADMUX = (1 << ADLAR) | (1 << MUX1) | (1 << MUX0);

    /* Disable the digital input buffer on the analog pin. */
    DIDR0 = (1 << ADC3D);

    /* Enable the ADC; prescaler /8 -> 125 kHz (needs 50-200 kHz). */
    ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0);
}

static uint8_t adc_read8(void)
{
    ADCSRA |= (1 << ADSC);             /* start a conversion */
    while (ADCSRA & (1 << ADSC)) { }   /* wait until it finishes */
    return ADCH;                       /* 8-bit result, 0-255 */
}

/* _delay_ms() needs a compile-time constant, so wait in 1 ms steps. */
static void delay_ms_var(uint16_t ms)
{
    while (ms--) {
        _delay_ms(1);
    }
}

int main(void)
{
    DDRB |= (1 << LED_PIN);            /* LED pin as output */
    adc_init();

    for (;;) {
        uint16_t half_period = MIN_DELAY_MS + (uint16_t)adc_read8() * MS_PER_STEP;

        PORTB ^= (1 << LED_PIN);       /* toggle the LED */
        delay_ms_var(half_period);
    }
}
