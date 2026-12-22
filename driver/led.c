#include "led.h"


void led_Init(LED_tbl *led)
{   
    *(led->port - 1) = 0xFF;
    // DDRD = 0b11111111;
}

void led_move(LED_tbl *led)
{
    *(led->port) = 0b00000001;
    // PORTD = 0b00000001;
    _delay_ms(300);
    *(led->port) = 0b00000010;
    _delay_ms(300);
    *(led->port) = 0b00000100;
    _delay_ms(300);
    *(led->port) = 0b00001000;
    _delay_ms(300);
}

void led_test(LED_tbl *led)
{
    led->pinNumber ++;
    *(led->port) = led->pinNumber;
}