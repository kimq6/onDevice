#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

void UART0_Init(void);
void UART0_Transmit(char data);
unsigned UARTO_Receive(void);

int main()
{
    UART0_Init();

    while(1)
    {
        UART0_Transmit(UART0_Receive());
    }
}

void UART0_Init(void)
{
    UBRR0H = 0x00;
    UBRR0L = 207;

    UCSR0A |= (1<<U2X0);
    UCSR0B |= (1<<RXEN0) | (1<<TXEN0);
    // UCSR0B &= ~(1<<UCSZ02);
    // UCSR0C |= (1<<UCSZ01) | (1<<UCSZ00);
}

void UART0_Transmit(char data)
{
    while(!(UCSR0A & (1<<UDRE0)));
    UDR0 = data;
}

unsigned UARTO_Receive(void)
{
    while(!((UCSR0A) & (1<<RXC0)));
    return UDR0;
}
