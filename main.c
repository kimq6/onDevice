#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용

int main()
{
    DDRG = 0x00;        // G포트 입력으로 설정
    DDRD = 0xFF;        // D포트(LED) 출력으로 설정

    while (1)
    {
        if(PING & (1 << 1))     // PING의 가장 작은(1을 0번 민)자리가 1이면 참
        {
            PORTD = 0x00;       // 스위치를 안누르면
        }
        else                    // 스위치를 누르면
        {
            PORTD = 0xFF;
        }
    }
}
