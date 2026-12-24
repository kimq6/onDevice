#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용
#include "led.h"


#define FND_DATA_DDR    DDRC
#define FND_DATA_PORT   PORTC
#define FND_SELECT_DDR  DDRB
#define FND_SELECT_PORT PORTB


void FND_Display(uint16_t data);        // 함수의 원형 선언


int main()
{
    FND_DATA_DDR = 0xFF;
    FND_SELECT_DDR = 0xFF;

    FND_SELECT_PORT = 0x00;     // 모든 자릿수 LOW -> LED 끔
    FND_DATA_PORT = 0xFF;       // 모든 세그먼트 High -> off

    uint16_t count = 0;
    uint32_t timeTick = 0;
    uint32_t prevTime = 0;
    
    while (1)
    {   
        FND_Display(count);
        
        // 100ms 초과시에는 count를 증가
        if(timeTick - prevTime > 100)
        {
            prevTime = timeTick;
            count++;
        }
        _delay_ms(1);
        timeTick++;
    }
}


void FND_Display(uint16_t data)     // 실제 함수는 여기에 있음
{
    static uint8_t position = 0;    // static로 함수를 정의 했으니까 함수가 끝나도 값이 없어지지 않음

    uint8_t fndData[10] = 
    {
        0x3f, 0x06, 0x5b, 0x4f, 0x66,
        0x6d, 0x7d, 0x27, 0x7f, 0x67
    };

    switch (position)
    {
    case 0:
        // 첫번째 자리
        FND_SELECT_PORT |= (1<<0);                      // 0번째 자리 High
        FND_SELECT_PORT &= ~((1<<1) | (1<<2) | (1<<3));   // 1,2,3 번째 자리 Low

        // 천의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/1000]);

        break;
    case 1:
        // 두번째 자리
        FND_SELECT_PORT |= (1<<1);                      // 1번째 자리 High
        FND_SELECT_PORT &= ~((1<<0) | (1<<2) | (1<<3));   // 0,2,3 번째 자리 Low

        // 백의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/100%10]);

        break;
    case 2:
        // 세번째 자리
        FND_SELECT_PORT |= (1<<2);                      // 2번째 자리 High
        FND_SELECT_PORT &= ~((1<<0) | (1<<1) | (1<<3));   // 0,1,3 번째 자리 Low

        //십의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/10%10]);

        break;
    case 3:
        // 네번째 자리
        FND_SELECT_PORT |= (1<<3);                      // 3번째 자리 High
        FND_SELECT_PORT &= ~((1<<0) | (1<<1) | (1<<2));   // 0,1,2 번째 자리 Low

        // 일의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data%10]);

        break;    
    }    
    position++;                     // 다음 자리로 이동
    position = position % 4;        // 자릿수 이동을 0~3 으로 제한
}