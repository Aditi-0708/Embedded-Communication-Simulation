#include "gpio.h"
#include "register.h"

void GPIO_Init(void)
{
 GPIO_DIR_REG=0x00;
 GPIO_OUT_REG=0x00;
 GPIO_IN_REG=0x00;
}

void GPIO_SetpinDirection(unsigned char pin,unsigned char direction){
    if(direction==OUTPUT){
        GPIO_DIR_REG |= (1<<pin);
    }
    else if(direction==INPUT){
        GPIO_DIR_REG &= ~(1<<pin);
    }
}

void GPIO_WritePin(unsigned char pin, unsigned char value)
{
    // Check that pin is configured as output
    if(GPIO_DIR_REG & (1 << pin))
    {
        if(value == HIGH)
        {
            GPIO_OUT_REG |= (1 << pin);
        }
        else
        {
            GPIO_OUT_REG &= ~(1 << pin);
        }
    }
}
unsigned char GPIO_ReadPin(unsigned char pin){  
    //Return the current input state 
    if(GPIO_IN_REG & (1 << pin))
    {
        return 1;
    }
    else
    {
        return 0;
    } 
}
void GPIO_TogglePin(unsigned char pin)
{
    // Check that pin is configured as output
    if(GPIO_DIR_REG & (1 << pin))
    {
        GPIO_OUT_REG ^= (1 << pin);
    }
}

