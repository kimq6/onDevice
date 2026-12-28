#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

static void Timer0_CTC_OC0_1KHz_Init()
{
    DDRB |= (1<<PB4);       // B핀 출력으로
    TCCR0 = 0x00;           // 타이머 정지
    TCNT0 = 0x00;           // 타이머 카운터 초기화

    OCR0 = 249;

    TIFR |= (1<<OCF0);      // 플래그 초기화

    TCCR0 |= (1<<COM00) | (1<<WGM01) | (1<<CS02);   // CTC 모드, Toggle, 분주비 64 (Table 14-2, 14-3, 14-6 참고)

    TCCR0 |= (1<<CS00);             // N=128
}

int main()
{
    Timer0_CTC_OC0_1KHz_Init();

    while(1)
    {

    }
}
