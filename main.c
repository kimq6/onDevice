#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

int main()
{
    DDRB = 0x10;
    TCCR0 = 0x6C;
    OCR0 = 64;      // 256/4

    while(1)
    {
        for(uint8_t i = 0; i <= 255; i++)
        {
            OCR0 = i;
            _delay_ms(50);
        }
    }
}