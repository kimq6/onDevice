#include "uart0_int.h"

static int uartPutChar(char data, FILE *stream)
{
    (void)stream;

    uartTransmit(data);
    return 0;
}

static FILE OUTPUT = FDEV_SETUP_STREAM(uartPutChar, NULL, _FDEV_SETUP_WRITE);

void uartInit()
{
    UBRR0H = 0x00;
    UBRR0L = 0xCF;          // 207 넣기

    UCSR0A |= (1<<U2X0);    // 2배속
    UCSR0B |= (1<<RXEN0);   // 수신가능
    UCSR0B |= (1<<TXEN0);   // 송신가능
    UCSR0B |= (1<<RXCIE0);  // 인터럽트 활성화
    // UCSR0C는 의도한 설정이 기본설정이라 따로 설정할 필요 없음

    stdout = &OUTPUT;
}

void uartTransmit(char data)
{
    while(!(UCSR0A & (1<<UDRE0)));
    UDR0 = data;
}

unsigned char uartReceive()
{
    while(!(UCSR0A & (1<<RXC0)));
    return UDR0;
}