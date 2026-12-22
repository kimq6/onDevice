#include <avr/io.h>
#include <util/delay.h>

int main()
{
    DDRD = 0xFF;
    PORTD = 0x00;

    uint16_t a = 0, b = 0;

    while (1)
    {
        _delay_ms(1);
        if(++a >= 250)
        {
            a = 0;
            PORTD ^= (1 << PD0);
        }
        if(++b >= 500)
        {
            b = 0;
            PORTD ^= (1 << PC1);
        }
    }
}
