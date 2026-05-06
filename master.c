#include <avr/io.h>
#include <util/delay.h>

void adc_init()
{
    ADMUX = 0x60;
    ADCSRA = 0x86;
}

uint8_t adc_read()
{
    ADCSRA = ADCSRA | 0x40;
    while((ADCSRA & 0x40) != 0);
    return ADCH;
}

void spi_init()
{
    DDRB = 0b10110000;
    PORTB = PORTB | (1<<PB4);
    SPCR = 0x51;
}

void spi_send(uint8_t val)
{
    PORTB = PORTB & ~(1<<PB4);
    SPDR = val;
    while((SPSR & 0x80) == 0);
    PORTB = PORTB | (1<<PB4);
}

int main()
{
    uint8_t reading;
    adc_init();
    spi_init();

    while(1)
    {
        reading = adc_read();
        spi_send(reading);
        _delay_ms(10);
    }

    return 0;
}