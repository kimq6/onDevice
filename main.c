#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

#include "uart0_int.h"

char rxBuff[100] = {0};                     // 문자열 저장할 배열
volatile uint8_t rxFlag = 0;

ISR(USART0_RX_vect)     // ISR(interrupt service routine) / () 안에는 조건
{
    static uint8_t rxHead = 0;
    uint8_t rxData = UDR0;      // 수신부 데이터 rxData에 저장

    if(rxData == '\n' || rxData == '\r')    // 줄바꿈 문자면
    {
        rxBuff[rxHead] = '\0';              // 널 문자를 붙이기
        rxHead = 0;                         // rxHead 증가된거 초기화
        rxFlag = 1;                         // 수신 끝 플래그
    }
    else
    {
        if(rxHead < sizeof(rxBuff) - 1)     // 어차피 1바이트라서 sizeof()만 쓴다. -1은 인덱스라서
        {
            rxBuff[rxHead++] = rxData;
        }
    }
}

int main(void)
{
    uartInit();

    sei();

    while(1)
    {
        if(rxFlag == 1)
        {
            rxFlag = 0;

            printf("%s\r\n",rxBuff);
        }
    }
}
