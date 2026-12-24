#include "fnd4.h"

void FND_Display(uint16_t data)     // 실제 함수는 여기에 있음
{
    static uint8_t position = 0;    // static로 함수를 정의 했으니까 함수가 끝나도 값이 없어지지 않음

    uint8_t fndData[10] = 
    {
        0x3f, 0x06, 0x5b, 0x4f, 0x66,
        0x6d, 0x7d, 0x27, 0x7f, 0x67
    };

    switch (position)
    {
    case 0:
        // 첫번째 자리
        FND_SELECT_PORT |= (1<<0);                      // 0번째 자리 High
        FND_SELECT_PORT &= ~((1<<1) | (1<<2) | (1<<3));   // 1,2,3 번째 자리 Low

        // 천의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/1000]);

        break;
    case 1:
        // 두번째 자리
        FND_SELECT_PORT |= (1<<1);                      // 1번째 자리 High
        FND_SELECT_PORT &= ~((1<<0) | (1<<2) | (1<<3));   // 0,2,3 번째 자리 Low

        // 백의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/100%10]);

        break;
    case 2:
        // 세번째 자리
        FND_SELECT_PORT |= (1<<2);                      // 2번째 자리 High
        FND_SELECT_PORT &= ~((1<<0) | (1<<1) | (1<<3));   // 0,1,3 번째 자리 Low

        //십의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data/10%10]);

        break;
    case 3:
        // 네번째 자리
        FND_SELECT_PORT |= (1<<3);                      // 3번째 자리 High
        FND_SELECT_PORT &= ~((1<<0) | (1<<1) | (1<<2));   // 0,1,2 번째 자리 Low

        // 일의 자리를 구해야지
        FND_DATA_PORT = trans_portC((uint8_t)~fndData[data%10]);

        break;    
    }    
    position++;                     // 다음 자리로 이동
    position = position % 4;        // 자릿수 이동을 0~3 으로 제한
}