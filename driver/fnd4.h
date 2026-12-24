#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

#define FND_DATA_DDR    DDRC
#define FND_DATA_PORT   PORTC
#define FND_SELECT_DDR  DDRB
#define FND_SELECT_PORT PORTB

void FND_Display(uint16_t data);
