#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

static volatile uint32_t systemTick = 0;

static void Timer0_CTC_1ms_Interrupt_Init()
{
    TCCR0 = 0x00;
    TCNT0 = 0x00;
    OCR0 = 249;

    TIFR |= (1<<OCF0);
    TIMSK |= (1<<OCIE0);    // CTC 인터럽트 활성화

    TCCR0 |= (1<<WGM01) | (1<<CS02);    // CTC, 분주비 64
}

ISR(TIMER0_COMP_vect)
{
    systemTick++;
}

uint32_t millis()
{
    uint32_t ms;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)   // 변수 읽기가 끝나면 이전 인터럽트 허용상태를 복귀시켜줌
    {
        ms = systemTick;
    }
    return ms;
}

int main()
{
    DDRD = 0xFF;
    
    Timer0_CTC_1ms_Interrupt_Init();
    sei();

    uint32_t prevTime = millis();

    while(1)
    {
        uint32_t currTime = millis();
        if(currTime - prevTime >= 500)
        {
            prevTime = currTime;
            PORTD ^= 0xff;
        }
    }
}