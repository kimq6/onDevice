#include <avr/io.h>
#include <stdint.h>

void UART0_Init(void);
void UART0_Transmit(char data);
unsigned UART0_Receive(void);
