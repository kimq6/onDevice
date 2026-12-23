#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용

#define LED_DDR     DDRD
#define LED_PORT    PORTD
#define BUTTON_DDR  DDRG
#define BUTTON_PIN  PING
#define BUTTON_ON   0
#define BUTTON_OFF  1
#define BUTTON_TOG  2

enum {PUSHED, RELEASED};
enum {NO_ACT, ACT_PUSH, ACT_RELEASE};

typedef struct
{
    volatile uint8_t *ddr;          // ddr 주소
    volatile uint8_t *pin;          // pin 주소
             uint8_t btnPin;        // 지금 버튼 상태 넣을거
             uint8_t prevState;     // 이전 버튼 상태 넣을거
}BUTTON_cfg;

void buttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum)
{
    // 초기상태
    button->ddr = ddr;      // 앞의 ddr은 BUTTON_cfg 안에 있는 *ddr, 뒤의 ddr은 함수 인자로 받은 *ddr
    button->pin = pin;
    button->btnPin = pinNum;
    button->prevState = RELEASED;   // enum의 2번째꺼를 넣는거라 사실상 1 넣는거다.
    *button->ddr &= ~(1 << button->btnPin);     // *button->ddr 은 *(button->ddr) 이다. (-> 연산 앞에는 주소만 있기 때문)
}

uint8_t buttonGetState(BUTTON_cfg *button)
{
    uint8_t currState = *button->pin & (1 << button->btnPin);
    //currState에 버튼 상태를 불러온다

    if((currState == PUSHED) && (button->prevState == RELEASED))
    {
        _delay_ms(50);
        button->prevState = PUSHED;
        return ACT_PUSH;
    }
    else if ((currState != PUSHED) && (button->prevState == PUSHED))
    {
        _delay_ms(50);
        button->prevState = RELEASED;
        return ACT_RELEASE;
    }

    return NO_ACT;
}

int main()
{
    LED_DDR = 0xFF;

    BUTTON_cfg btnOn;
    BUTTON_cfg btnOff;

    //Init
    buttonInit(&btnOn, &BUTTON_DDR, &BUTTON_PIN, BUTTON_ON);
    buttonInit(&btnOff, &BUTTON_DDR, &BUTTON_PIN, BUTTON_OFF);

    while(1)
    {
        if(buttonGetState(&btnOn) == ACT_RELEASE)
        {
            LED_PORT = 0xFF;
        }
        if(buttonGetState(&btnOff) == ACT_RELEASE)
        {
            LED_PORT = 0x00;
        }
    }
}
