#include <avr/io.h>

void spi_init()
{
    DDRB = 0b01000000;
    SPCR = 0x40;
}

uint8_t spi_receive()
{
    while((SPSR & 0x80) == 0);
    return SPDR;
}

void pwm_init()
{
    DDRD = DDRD | (1<<PD5);
    TCCR1A = 0b10000001;
    TCCR1B = 0b00001011;
    OCR1A = 0;
}

void set_speed(uint8_t s)
{
    OCR1A = s;
}

int main()
{
    uint8_t val;
    spi_init();
    pwm_init();

    while(1)
    {
        val = spi_receive();
        set_speed(val);
    }

    return 0;
}