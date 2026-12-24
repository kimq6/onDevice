#include <avr/io.h>
#include <util/delay.h>

#define FND_DDR  DDRB
#define FND_PORT PORTB

uint8_t trans_portA(uint8_t port);
void fndInit();