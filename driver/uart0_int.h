#include <avr/io.h>
#include <stdio.h>
#include <avr/interrupt.h>

void uartInit();
void uartTransmit(char data);
unsigned char uartReceive();
