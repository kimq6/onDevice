#include "button.h"

void buttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum)
{
    button->ddr = ddr;
    button->pin = pin;
    button->btnPin = pinNum;
    button->prevState = RELEASED;       // 초기화 할때.. 아무것도 안누른 상태로 시작 하려고 해
    *button->ddr &= ~(1 << button->btnPin);
}

uint8_t buttonGetState(BUTTON_cfg *button)
{
    uint8_t currState = *button->pin & (1 << button->btnPin);       // 버튼의 상태를 읽어옴

    if((currState == PUSHED) && (button->prevState == RELEASED))    // 안누른 상태에서 누르면
    {
        _delay_ms(50);                                              // 채터링 방지를 위한 디바운스 코드
        button->prevState = PUSHED;                                 // 버튼의 상태를 누른 상태로 변경하고
        return ACT_PUSH;                                            // 리턴값을 눌렀다고 반환
    }
    else if((currState != PUSHED) && (button->prevState == PUSHED)) // 버튼을 누른 상태에서 손을 떼면
    {
        _delay_ms(50);                                              // debounce code
        button->prevState = RELEASED;                               // 버튼의 상태를 안 누른 상태로 변경하고
        return ACT_RELEASE;                                         // 리턴값을 버튼이 떨어졌음은 반환
    }
    
    return NO_ACT;                                                  // 아무것도 안했을때...안했다고 반환
}
