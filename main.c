#include <avr/io.h>
#include <util/delay.h>


int main()
{
    DDRD = 0xFF;
    PORTD = 0x00;

    typedef enum
    {
        ALL,
        EVEN,
        ODD,
        OFF
    }MODE_tbl;
    
    MODE_tbl mode = ALL;

    while (1)
    {
        switch (mode)       // switch로 각각을 번갈아가면서 실행
        {
        case ALL:
            PORTD = 0xFF;   // 11111111
            mode = EVEN;
            break;
        case EVEN:
            PORTD = 0x55;   // 01010101
            mode = ODD;
            break;
        case ODD:
            PORTD = 0xAA;   // 10101010
            mode = OFF;
            break;
        case OFF:
            PORTD = 0;      // 00000000
            mode = ALL;
            break;
        }
        _delay_ms(500);
    }
}
