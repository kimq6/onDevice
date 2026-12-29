#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

int main()
{
    DDRB |= (1<<PB5);

    TCCR1A |= (1<<COM1A1) | (1<<WGM11);
    TCCR1B |= (1<<WGM13) | (1<<WGM12) | (1<<CS11) | (1<<CS10);
    TCCR1C |= 0x00;

    ICR1 = 4999;
    // OCR1A = 1249;

    while(1)
    {
        OCR1A = 500;
        _delay_ms(1000);
        OCR1A = 375;
        _delay_ms(500);
        OCR1A = 250;
        _delay_ms(500);
    }
}
