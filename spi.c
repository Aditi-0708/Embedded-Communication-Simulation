#include"spi.h"
#include "spi_register.h"

void SPI_Init(void){

    // Reset registers 
    SPI_DATA_REG=0;
    SPI_STATUS_REG=0;
    SPI_CONTROL_REG=0;

    //Enable SPI 
    SPI_CONTROL_REG |= (1<<SPE_BIT);

    //Configure SPI as Master
    SPI_CONTROL_REG |= (1<<MSTR_BIT);

}
 
void SPI_LoadSlaveData(unsigned char data){ 
     /* Simulation helper:
       Load data that the virtual slave will send */

    SPI_SLAVE_DATA_REG=data; //data=0x3c
}
void SPI_SelectSlave(void)
{
    //Pull SS line LOW
    SPI_SS_REG = 0;
}
void SPI_DeselectSlave(void)
{
    //Release SS line HIGH
    SPI_SS_REG = 1;
    
}

unsigned char SPI_Transfer(unsigned char data){
    unsigned char received_data;

    //Check whether slave is selected 
    if(SPI_SS_REG == 1)
    {
        return 0;
    }

    //Clear Transfer Complete Flag 
    SPI_STATUS_REG &= ~(1 << SPIF_BIT);  

    // CPU writes data into Master Data Register 
    SPI_DATA_REG = data;

    /*
      Save both values before exchange.
      This represents the simultaneous
      full-duplex transfer.
     */
    unsigned char master_data=SPI_DATA_REG;     
    unsigned char slave_data=SPI_SLAVE_DATA_REG;

    //Simulate simultaneous exchange 
    SPI_DATA_REG= slave_data;
    SPI_SLAVE_DATA_REG= master_data;

    //transfer complete
    SPI_STATUS_REG=SPI_STATUS_REG | (1<<SPIF_BIT); 

    // Master receives slave data
    received_data=SPI_DATA_REG;
    return received_data;
}