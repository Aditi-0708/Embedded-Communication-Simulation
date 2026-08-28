#include "spi_register.h"

unsigned char SPI_DATA_REG = 0;
unsigned char SPI_STATUS_REG = 0;
unsigned char SPI_CONTROL_REG = 0;

//virtual slave
unsigned char SPI_SLAVE_DATA_REG=0; 

/* 1 = HIGH = Slave not selected
   0 = LOW  = Slave selected */
unsigned char SPI_SS_REG = 1; 