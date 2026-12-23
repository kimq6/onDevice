#include "button.h"
#include "led.h"

int main()
{
    uint8_t FND_Number[] =
    {
        0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x27, 0x7F, 0x67
    };

    int count = 0;
    DDRA = 0xFF;

    while (1)
    {
        PORTA = LED7_trans(FND_Number[count]);
        count = (count +1) % 10;
        _delay_ms(500);
    }
}
