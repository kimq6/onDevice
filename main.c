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

enum {PUSHED, RELEASED};        // 버튼 눌린 상태가 눌렀을때 0이고 땠을때 1이라서 ㅇㅅㅇ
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
    // btnPin = pinNum 만큼 1을 옮겨서 ~&연산 == pinNum 자리에 0을 넣는거임
}

uint8_t buttonGetState(BUTTON_cfg *button)
// 인자로 넣어준 버튼을 검사해서 누르면 1, 누르지 않으면 2를 반환, 변한게 없으면 0을 반환
{
    uint8_t currState = *button->pin & (1 << button->btnPin);
    //currState = *(&PING) & (1을 (버튼위치) 만큼 옮긴거)
    //          = 버튼위치와 & 연산을 한다는건, 버튼위치 빼고는 다 0으로 만들겠다는것
    //          PING(눌린상태 표시)의 버튼위치만 보려고(누르면 0, 평소 1)

    if((currState == PUSHED) && (button->prevState == RELEASED))
    // 만약 PING의 특정 위치가 PUSHED(==0)이고, 이전 상태가 눌리지 않았던 상태라면
    // = 버튼을 누르면
    {
        _delay_ms(50);
        button->prevState = PUSHED;     // 이전상태 변경
        return ACT_PUSH;                // 1을 반환
    }
    else if ((currState != PUSHED) && (button->prevState == PUSHED))
    {
        _delay_ms(50);
        button->prevState = RELEASED;
        return ACT_RELEASE;             // 2를 반환
    }

    return NO_ACT;      // 0을 반환
}

int main()
{
    LED_DDR = 0xFF;
    //DDRD = 0xFF;

    BUTTON_cfg btnOn;
    BUTTON_cfg btnOff;

    //Init
    buttonInit(&btnOn, &BUTTON_DDR, &BUTTON_PIN, BUTTON_ON);
    //buttonInit(&btnOn, &DDRG, &PING, 0);
    buttonInit(&btnOff, &BUTTON_DDR, &BUTTON_PIN, BUTTON_OFF);
    //buttonInit(&btnOff, &DDRG, &PING, 1);

    while(1)
    {
        if(buttonGetState(&btnOn) == ACT_RELEASE)
        {
            LED_PORT = 0xFF;
            //PORTD = 0xFF;
        }
        if(buttonGetState(&btnOff) == ACT_RELEASE)
        {
            LED_PORT = 0x00;
            //PORTD = 0x00;
        }
    }
}
