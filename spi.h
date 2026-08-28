#ifndef SPI_H
#define SPI_H

#include "spi_register.h"

/* Status Register Bits */
#define SPIF_BIT    0
#define WCOL_BIT    1

/* Control Register Bits */
#define SPE_BIT     0
#define MSTR_BIT    1

void SPI_Init(void);
void SPI_LoadSlaveData(unsigned char data); 
unsigned char SPI_Transfer(unsigned char data);
void SPI_SelectSlave(void);
void SPI_DeselectSlave(void);

#endif