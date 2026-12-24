#include "uart0.h"
#include "fnd.h"
#include "button.h"

int main()
{
    UART0_Init();
    DDRA = 0xff;
    DDRD = 0xff;

    uint8_t num_data[] = {0x7e, 0x12, 0xbc, 0xb6, 0xd2, 0xe6, 0xee, 0x72, 0xfe, 0xf2};
    uint8_t num0 = 0x30;
    uint8_t select_num;

    while(1)
    {
        UART0_Transmit(UART0_Receive());

        uint8_t udr_0 = UDR0;

        if(num0 <= udr_0 && udr_0 < num0 + 10)
        {
            select_num = udr_0 - num0;
            PORTA = num_data[select_num];
        }
        else
        {
            PORTD = 0xff;
        }
    }
}
