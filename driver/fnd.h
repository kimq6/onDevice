#include <avr/io.h>
#include <util/delay.h>

#define FND_DDR  DDRA
#define FND_PORT PORTA

uint8_t trans_portA(uint8_t port);
void fndInit();