#include "extint.h"

static volatile uint8_t count = 0;

ISR(INT0_vect)
{
    count++;
    if(count > 9)       // 9를 초과하면 0으로 초기화
    {
        count = 0;
    }
}

ISR(INT1_vect)
{
    if(count == 0)      // 언더플로우 방지
    {
        count = 9;
    }
    else
    {
        count --;
    }
}

void extInt_Init()
{
    count = 0;

    DDRD &= ~((1<<PD0) | (1<<PD1));         // INT0, INT1 을 입력으로 설정 (not and로 하면 해당 비트마스크가 0으로 된다.)
    EICRA |= (1<<ISC11) | (1<<ISC01);       // Table 13-1 참고, 
    EIMSK |= (1<<INT0) | (1<<INT1);         // 13.1.3 참고
    EIFR |= (1<<INTF0) | (1<<INTF1);        // 13.1.4 참고
}

uint8_t extIntGetCount()
{
    return count;
}