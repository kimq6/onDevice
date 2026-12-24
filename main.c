#include "uart0.h"

int main()
{
    UART0_Init();       // uart0 을 초기화

    while (1)
    {
        UART0_Transmit(UART0_Receive());
    }
}
