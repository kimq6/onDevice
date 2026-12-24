#include "uart0.h"
#include "led.h"
#include "fnd.h"

int main()
{
    UART0_Init();
    DDRA = 0xff;

    while (1)
    {
        UART0_Transmit(UART0_Receive());

        if(UDR0 == 0x30) // 0
        {
            PORTA = 0x7e;
        }
        if(UDR0 == 0x31) // 1
        {
            PORTA = 0x12;
        }
        if(UDR0 == 0x32) // 2
        {
            PORTA = 0xbc;
        }
        if(UDR0 == 0x33) // 3
        {
            PORTA = 0xb6;
        }
        if(UDR0 == 0x34) // 4
        {
            PORTA = 0xd2;
        }
        if(UDR0 == 0x35) // 5
        {
            PORTA = 0xe6;
        }
        if(UDR0 == 0x36) // 6
        {
            PORTA = 0xee;
        }
        if(UDR0 == 0x37) // 7
        {
            PORTA = 0x72;
        }
        if(UDR0 == 0x38) // 8
        {
            PORTA = 0xfe;
        }
        if(UDR0 == 0x39) // 9
        {
            PORTA = 0xf2;
        }
    }
}
