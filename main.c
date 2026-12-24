#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include "led.h"
#include "fnd4.h"

int main()
{
    FND_DATA_DDR = 0xFF;
    FND_SELECT_DDR = 0xFF;

    FND_SELECT_PORT = 0x00;     // 모든 자릿수 LOW -> LED 끔
    FND_DATA_PORT = 0xFF;       // 모든 세그먼트 High -> off

    uint16_t count = 0;
    uint32_t timeTick = 0;
    uint32_t prevTime = 0;
    
    while (1)
    {   
        FND_Display(count);
        
        // 100ms 초과시에는 count를 증가
        if(timeTick - prevTime > 10)
        {
            prevTime = timeTick;
            count++;
        }
        _delay_ms(10);
        timeTick++;
    }
}
