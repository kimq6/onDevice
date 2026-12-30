#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

// LCD에서 자주 사용하는 명령어
#define LCD_CMD_CLEAR               0x01
#define LCD_CMD_HOME                0x02
#define LCD_CMD_ENTRY_INCREMENT     0x06
#define LCD_CMD_DISPLAY_OFF         0x08
#define LCD_CMD_DISPLAY_ON          0x0C
// #define LCD_CMD_FUNCTION_8BIT       0x38
#define LCD_CMD_FUNCTION_4BIT       0x28

#define LCD_CMD_SET_CGRAM           0x40
#define LCD_CMD_SET_DDRAM           0x80

void LCD_Init();
void LCD_WriteCommand(uint8_t command);
void LCD_WriteData(uint8_t data);
void LCD_Clear();
void LCD_GotoXY(uint8_t row, uint8_t col);
void LCD_WriteString(const char *string);
void LCD_WriteStringXY(uint8_t row, uint8_t col, const char *string);