#include "lcd_4bit.h"


#define LCD_DATA_DDR        DDRF
#define LCD_DATA_PORT       PORTF
#define LCD_DATA_MASK       0xF0;


#define LCD_CTRL_DDR        DDRE
#define LCD_CTRL_PORT       PORTE

#define LCD_RS_PIN          PE5
#define LCD_RW_PIN          PE6
#define LCD_E_PIN           PE7

#define LCD_NOMAL_DELAY_US  50
#define LCD_CLEAR_DELAY_MS  2


static void LCD_SetNibble(uint8_t nibble)
{
    LCD_DATA_PORT = (uint8_t)((LCD_DATA_PORT & 0x0F) | ((nibble & 0x0F) << 4));
}


static void LCD_PulseEnable()
{
    // 항상 LOW에서 펄스가 시작
    LCD_CTRL_PORT &= (uint8_t)~(1<<LCD_E_PIN);
    _delay_us(1);

    // E -> High
    LCD_CTRL_PORT |= (1<<LCD_E_PIN);
    _delay_us(1);

    // E -> Low -> Write동작이 확정
    LCD_CTRL_PORT &= (uint8_t)~(1<<LCD_E_PIN);
    _delay_us(1);
}

static void LCD_WriteInitNibble(uint8_t nibble)
{
    LCD_CTRL_PORT &= (uint8_t)~(1<<LCD_RS_PIN);
    LCD_CTRL_PORT &= (uint8_t)~(1<<LCD_RW_PIN);

    LCD_SetNibble(nibble);
    LCD_PulseEnable();
}

static void LCD_WriteByte(uint8_t value)
{
    // D7~D4 전송
    LCD_SetNibble((uint8_t)(value >> 4));
    LCD_PulseEnable();
    // D3~D0 전송
    LCD_SetNibble((uint8_t)(value & 0x0F));
    LCD_PulseEnable();
}



void LCD_Init()
{
    // 데이터 연결선중에 상위4비트만 쓰겠다...(출력으로)
    LCD_DATA_DDR |= LCD_DATA_MASK;
    LCD_DATA_PORT &= (uint8_t)~LCD_DATA_MASK;

    LCD_CTRL_DDR |= (1<<LCD_RS_PIN) | (1<<LCD_RW_PIN) | (1<<LCD_E_PIN);
    LCD_CTRL_PORT &= (uint8_t)~((1<<LCD_RS_PIN) | (1<<LCD_RW_PIN) | (1<<LCD_E_PIN));

    _delay_ms(20);

    LCD_WriteInitNibble(0x03);
    _delay_ms(5);

    LCD_WriteInitNibble(0x03);
    _delay_us(200);

    LCD_WriteInitNibble(0x03);
    _delay_us(50);

    LCD_WriteInitNibble(0x02);
    _delay_us(50);

    LCD_WriteCommand(LCD_CMD_FUNCTION_4BIT);
    LCD_WriteCommand(LCD_CMD_DISPLAY_OFF);
    LCD_Clear();
    LCD_WriteCommand(LCD_CMD_ENTRY_INCREMENT);
    LCD_WriteCommand(LCD_CMD_DISPLAY_ON);
}

void LCD_WriteCommand(uint8_t command)
{
    LCD_CTRL_PORT &= (uint8_t)~(1<<LCD_RS_PIN); // 명령어 모드
    LCD_CTRL_PORT &= (uint8_t)~(1<<LCD_RW_PIN); // 쓰기 모드

    LCD_WriteByte(command);     // 명령어 1바이트를 순차대로 4비트씩 보냄

    if((command == LCD_CMD_CLEAR) || (command == LCD_CMD_HOME))
    {
        _delay_ms(LCD_CLEAR_DELAY_MS);
    }
    else
    {
        _delay_us(LCD_NOMAL_DELAY_US);
    }
}

void LCD_WriteData(uint8_t data)
{
    LCD_CTRL_PORT |= (1<<LCD_RS_PIN);               // rs = 1 데이터 선택
    LCD_CTRL_PORT &= (uint8_t)~(1<<LCD_RW_PIN);     // rw = 0 쓰기동작

    LCD_WriteByte(data);

    _delay_us(LCD_NOMAL_DELAY_US);
}

void LCD_Clear()
{
    LCD_WriteCommand(LCD_CMD_CLEAR);
}

void LCD_GotoXY(uint8_t row, uint8_t col)
{
    uint8_t ddramAddress;

    // 2행 이니까...1까지 제한
    if(row > 1)
    {
        row = 1;
    }
    // 16열 이니까..15까지 제한
    if(col > 15)
    {
        col = 15;
    }

    if(row == 0)
    {
        ddramAddress = col;
    }
    else
    {
        ddramAddress = (uint8_t)(0x40 + col);
    }

    LCD_WriteCommand((uint8_t)(LCD_CMD_SET_DDRAM | ddramAddress));
}

void LCD_WriteString(const char *string)
{
    // NULL 포인터가 들어오면 암것도 안함
    if(string == 0)
    {
        return;
    }
    // 문자열이 오면 '\0' 를 만날때 까지 출력
    while(*string != '\0')
    {
        LCD_WriteData((uint8_t)*string);
        string++;
    }
}

void LCD_WriteStringXY(uint8_t row, uint8_t col, const char *str)
{
    LCD_GotoXY(row, col);
    LCD_WriteString(str);
}


