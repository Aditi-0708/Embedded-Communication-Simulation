#ifndef I2C_H
#define I2C_H
#include "i2c_register.h"

//control register bits
#define I2C_ENABLE_BIT 0
#define START_BIT      1
#define STOP_BIT       2

//status register bits
#define ACK_BIT 0
#define Busy_Bit 1

void I2C_init(void);
void I2C_Start(void);
void I2C_Stop(void);
int I2C_SendAddress(unsigned char address);
void I2C_WriteByte(unsigned char data);
unsigned char I2C_ReadByte(void);

#endif
