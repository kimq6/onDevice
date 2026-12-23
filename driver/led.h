#include <avr/io.h>
#include <util/delay.h>

#define LED_DDR     DDRD
#define LED_PORT    PORTD

uint8_t trans_portA(uint8_t port);
uint8_t trans_portC(uint8_t port);
