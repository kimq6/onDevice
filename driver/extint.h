#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

void extInt_Init();
uint8_t extIntGetCount();