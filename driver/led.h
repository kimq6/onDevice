#include <avr/io.h>
#include <util/delay.h>


#define LED_DDR     DDRD
#define LED_PORT    PORTD


// LED 구조체를 정의 할꺼야
typedef struct
{
    volatile uint8_t    *port;
    uint8_t             pinNumber;
}LED_tbl;


void led_Init(LED_tbl *led);
void led_move(LED_tbl *led);
void led_test(LED_tbl *led);
