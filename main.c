#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

int main()
{
    DDRB = 0x10;
    TCCR0 = 0x6C;   // 0b01101100
    OCR0 = 255;     // 256/4
}