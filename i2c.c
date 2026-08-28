#include "i2c_register.h"
#include "i2c.h"

void I2C_init(void){
    //Reset registers
    I2C_DATA_REG=0;
    I2C_STATUS_REG=0;
    I2C_CONTROL_REG=0;
    I2C_ADDRESS_REG=0;

    //ENABLE I2C
    I2C_CONTROL_REG|=(1<<I2C_ENABLE_BIT);
    
}
void I2C_Start(void){

    //Generate start condition
    I2C_CONTROL_REG |=(1<<START_BIT );

    //bus becomes busy
    I2C_STATUS_REG|= (1<<Busy_Bit);
    
}
void I2C_Stop(void){

    //Generate stop condition
    I2C_CONTROL_REG |= (1<<STOP_BIT);

    //Release the bus
    I2C_STATUS_REG &= ~(1<<Busy_Bit);
    
}
int I2C_SendAddress(unsigned char address){

    //store address into master address register
    I2C_ADDRESS_REG=address;

    //check whether virtual slave address matches
    if(I2C_ADDRESS_REG==I2C_SlaveADDRESS_REG){

        //simulate ACK
        I2C_STATUS_REG |= (1<<ACK_BIT);
        return 1;  
    }
    else{
        //Simulate NACK
        I2C_STATUS_REG &= ~(1<<ACK_BIT);
        return 0;
    }
    
}
void I2C_WriteByte(unsigned char data){

    //Do not transmit if slave did not acknowledge
    if(!(I2C_STATUS_REG & (1<<ACK_BIT))){
        return ;
    }

    //Cpu writes data to I2C data register
    I2C_DATA_REG=data;

    //simulate slave receiving data
    I2C_SLAVE_DATA_REG = I2C_DATA_REG;
           
}
unsigned char I2C_ReadByte(void){

    //do not read if slave did not acknowledge
    if(!(I2C_STATUS_REG & (1<<ACK_BIT))){
        return 0;
    }
    //simulate slave sending data
    I2C_DATA_REG=I2C_SLAVE_DATA_REG;

    return I2C_DATA_REG;

}