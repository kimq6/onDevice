#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용

#define BUTTON_DDR  DDRG
#define BUTTON_PIN  PING
#define BUTTON_ON   0
#define BUTTON_OFF  1
#define BUTTON_TOG  2

enum {PUSHED, RELEASED};
enum {NO_ACT, ACT_PUSH, ACT_RELEASE};

typedef struct
{
    volatile uint8_t    *ddr;
    volatile uint8_t    *pin;
    uint8_t             btnPin;
    uint8_t             prevState;
}BUTTON_cfg;

void buttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum);
uint8_t buttonGetState(BUTTON_cfg *button);
