#include "led.h"

uint8_t trans_portA(uint8_t port)
{
    static const uint8_t place[8] = {5, 4, 1, 2, 3, 6, 7, 0};
    uint8_t result = 0;

    for (int i = 0; i < 8; i++)     // i값 0,1,2,3,4,5,6,7에 대해 반복
    {
        uint8_t bit = (port >> i) & 1;  // i값 만큼 >>로 밀면 0번자리에 해당 비트가 오는데 그거랑 1이랑 & 하면 해당 자리의 비트가 0인지 1인지가 나온다
        result |= (bit << place[i]);    // 해당 비트를 리스트에 있는 값만큼 <<로 밀어서 result에 저장
    }

    return result;
}

uint8_t trans_portC(uint8_t port)
{
    static const uint8_t place[8] = {5, 7, 1, 3, 4, 6, 0, 2};
    uint8_t result = 0;

    for (int i = 0; i < 8; i++)     // i값 0,1,2,3,4,5,6,7에 대해 반복
    {
        uint8_t bit = (port >> i) & 1;  // i값 만큼 >>로 밀면 0번자리에 해당 비트가 오는데 그거랑 1이랑 & 하면 해당 자리의 비트가 0인지 1인지가 나온다
        result |= (bit << place[i]);    // 해당 비트를 리스트에 있는 값만큼 <<로 밀어서 result에 저장
    }

    return result;
}