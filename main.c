#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용


int main()
{
    DDRG = 0x00;        // G 포트를 입력으로 설정
    DDRD = 0xFF;        // LED 포트가 연결된거 출력 설정

    uint8_t ledData = 0x01;
    uint8_t buttonData;             // 버튼 입력을 받을 변수 선언    

    PORTD = 0x00;                   // LED 는 꺼진 상태로 출발

    while (1)
    {
        buttonData = PING;
        if((buttonData & (1 << 0)) == 0)
        {
            ledData = (ledData >> 7) | (ledData << 1);
            // >>7이든 <<1이든 총 8개라서 같은 동작인데, 범위를 넘어가면 사라지니까 |를 이용해서 0000000 되는 경우를 나머지 다른 하나가 보완해주는 용도다.
            PORTD = ledData;
            _delay_ms(300);
        }
        if((buttonData & (1 << 1)) == 0)
        {
            ledData = (ledData >> 1) | (ledData << 7);
            PORTD = ledData;
            _delay_ms(300);
        }
    }    
}
