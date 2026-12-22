#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용


// LED 제어에 필요한 정보를 하나의 구조체로 관리
typedef struct {
    volatile uint8_t *ddr;   // 데이터 방향 레지스터의 주소
    volatile uint8_t *port;  // 데이터 출력 레지스터의 주소
    uint8_t pin;            // LED가 연결된 핀 번호
    uint16_t interval;      // LED 상태 반전 주기(ms)
    uint16_t elapsed;       // 누적 경과 시간(ms)
} LED;


// LED 초기화 함수
// 구조체의 주소를 전달받아 해당 LED의 GPIO를 초기화
static void ledInit(LED *led)
{
    // 해당 핀의 PORT 비트를 0으로 설정
    // 출력 모드로 전환하기 전에 출력값을 LOW로 설정
    *led->port &= ~(1U << led->pin);

    // 해당 핀의 DDR 비트를 1로 설정
    // GPIO 핀을 출력 모드로 설정
    *led->ddr |= (1U << led->pin);
}


// LED 시간 갱신 및 상태 반전 함수
// 이 함수는 약 1ms마다 호출됨
static void ledTick(LED *led)
{
    // 경과 시간을 1 증가시킨 후 설정된 주기와 비교
    if (++led->elapsed >= led->interval)
    {
        // 설정된 주기에 도달하면 경과 시간을 초기화
        led->elapsed = 0;

        // XOR 연산을 이용하여 해당 핀의 출력 상태 반전
        // LOW -> HIGH
        // HIGH -> LOW
        *led->port ^= (1U << led->pin);
    }
}


int main(void)
{
    // LED 구조체 배열 선언 및 초기화
    // 각 LED는 자신의 GPIO 정보와 시간 정보를 가짐
    //
    // 초기화 순서:
    // {DDR 주소, PORT 주소, 핀 번호, 반전 주기, 경과 시간}

    LED leds[] = {
        {&DDRD, &PORTD, PC0, 250, 0},  // LED1: 250ms마다 반전
        {&DDRD, &PORTD, PC1, 500, 0},  // LED2: 500ms마다 반전
        {&DDRD, &PORTD, PC2, 750, 0}   // LED3: 750ms마다 반전
    };

    // 전체 배열 크기를 구조체 하나의 크기로 나누어
    // 배열에 포함된 LED의 개수를 계산
    // 현재 LED 개수는 3개
    const uint8_t size = sizeof(leds) / sizeof(leds[0]);


    // 모든 LED의 GPIO 초기화
    for (uint8_t i = 0; i < size; i++)
        ledInit(&leds[i]);  // 각 LED 구조체의 주소 전달


    // 메인 무한 반복문
    while (1)
    {
        // 약 1ms 동안 대기
        _delay_ms(1);

        // 모든 LED의 경과 시간을 각각 갱신
        for (uint8_t i = 0; i < size; i++)
            ledTick(&leds[i]);
    }
}