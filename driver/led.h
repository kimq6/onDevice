#include <avr/io.h>
#include <util/delay.h>

#define LED_DDR     DDRD
#define LED_PORT    PORTD

uint8_t LED7_trans(uint8_t ddra);
