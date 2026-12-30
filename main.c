#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

#include "lcd_4bit.h"

int main()
{
    char buffer[17];
    uint16_t count = 0;

    LCD_Init();

    LCD_WriteStringXY(0, 0, "Hello 4bit");

    while (1)
    {
        (void)sprintf(buffer, "Count : %-5du", (unsigned int)count);

        LCD_WriteStringXY(1, 0, buffer);
        count++;

        _delay_ms(100);

    }    
}