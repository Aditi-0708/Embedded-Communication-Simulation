#ifndef GPIO_H
#define GPIO_H

#include "register.h"

#define INPUT 0
#define OUTPUT 1
#define LOW 0
#define HIGH 1

void GPIO_Init(void);
void GPIO_SetpinDirection(unsigned char pin, unsigned char direction);
void GPIO_WritePin(unsigned char pin,unsigned char value);
unsigned char GPIO_ReadPin(unsigned char pin);  
void GPIO_TogglePin(unsigned char pin);

#endif
