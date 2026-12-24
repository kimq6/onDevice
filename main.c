#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용
#include "led.h"

#define FND_DATA_DDR    DDRC
#define FND_DATA_PORT   PORTC
#define FND_SELECT_DDR  DDRB
#define FND_SELECT_PORT PORTB

void FND_Display(uint16_t data);

int main()
{
    FND_DATA_DDR = 0xff;
    FND_SELECT_DDR = 0xff;

    FND_SELECT_PORT = 0x00;
    FND_DATA_PORT = 0xff;

    uint16_t count = 0;
    uint32_t timeTick = 0;
    uint32_t prevTime = 0;

    while(1)
    {
        FND_Display(count);

        if(timeTick - prevTime > 100)
        {
            prevTime = timeTick;
            count++;
        }
        _delay_ms(1);
        timeTick++;
    }
}

void FND_Display(uint16_t data)
{
    static uint8_t position = 0;

    uint8_t fndData[10] =
    {
        0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x27, 0x7f, 0x67
    };

    switch (position)
    {
    case 0:
        FND_SELECT_PORT |= (1<<0);                          // 0번 자리 high로
        FND_SELECT_PORT &= ~((1<<1) | (1<<2) | (1<<3));     // 나머지 자리 low로
        
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/1000]);       // data의 1000의자리가 몫이 된다.
        break;
    case 1:
        FND_SELECT_PORT |= (1<<1);                          // 1번 자리 high로
        FND_SELECT_PORT &= ~((1<<0) | (1<<2) | (1<<3));     // 나머지 자리 low로

        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/100%10]);     // data의 100의자리가 몫이 된다.
        break;
    case 2:
        FND_SELECT_PORT |= (1<<2);                          // 2번 자리 high로
        FND_SELECT_PORT &= ~((1<<0) | (1<<1) | (1<<3));     // 나머지 자리 low로

        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/10%10]);      // data의 10의자리가 몫이 된다.
        break;
    case 3:
        FND_SELECT_PORT |= (1<<3);                          // 3번 자리 high로
        FND_SELECT_PORT &= ~((1<<0) | (1<<1) | (1<<2));     // 나머지 자리 low로
        
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data%10]);         // data의 1의자리가 몫이 된다.
        break;
    }
    position++;
    position = position %4;
}