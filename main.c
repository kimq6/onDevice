#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

#include "extint.h"

uint8_t FND_Number[] =
{
    0x7e, 0x12, 0xbc, 0xb6, 0xd2, 0xe6, 0xee, 0x72, 0xfe, 0xf2
};


int main(void)
{
    DDRA = 0xFF;        // FND 연결 자리

    extInt_Init();
    sei();              // 전역 인터럽트 활성화

    uint8_t fndCount = 0;

    while (1)
    {
        fndCount = extIntGetCount();

        PORTA = (uint8_t)FND_Number[fndCount];
    }
}