#include "uart0.h"

int main()
{
    UART0_Init();
    DDRD = 0xff;

    while (1)
    {
        UART0_Transmit(UART0_Receive());

        if(UDR0 == 0x61) // a
        {
            PORTD = 0xff;
        }
        else if(UDR0 == 0x62) // b
        {
            PORTD = 0x00;
        }
        else
        {
            PORTD = 0xaa;
        }
    }
}
