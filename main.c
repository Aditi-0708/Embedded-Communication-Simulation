#include<stdio.h>
#include "gpio.h"
#include "register.h"
#include "uart.h"
#include "spi.h"
#include "i2c.h"
int main()
{
    /* ================= GPIO ================= */
    printf("GPIO:\n");
    GPIO_Init();
    printf("DDRA=%d\n",GPIO_DIR_REG );
    printf("PORTA=%d\n",GPIO_OUT_REG);

    GPIO_SetpinDirection(3,OUTPUT);
    GPIO_SetpinDirection(5, OUTPUT);

    GPIO_WritePin(3,HIGH);
    GPIO_WritePin(5, HIGH);

    printf("After configuring pin as ip or op: \n");
    printf("DDRA=0x%02X\n",GPIO_DIR_REG );

    printf("After write: \n");
    printf("PORTA=0x%02X\n",GPIO_OUT_REG);

    GPIO_ReadPin(3); 
    printf("PINA=0x%02X\n",GPIO_IN_REG); 

    GPIO_TogglePin(3);
    printf("after toggle: \n");
    printf("PORTA=0x%02X\n\n\n",GPIO_OUT_REG);
    


    /* ================= UART ================= */
    printf("UART:\n");
    UART_INIT( );
    printf("Baud Rate: %u\n",UART_BAUD_REGISTER);
    printf("Status Register: %d\n",UART_STATUS_REGISTER);
    printf("Control Register: %d\n",UART_CONTROL_REGISTER);
    
    printf("UART Initialized\n");

    UART_SendChar('A');
    printf("character transmitted: A\n");

    /*
      Simulation helper:
      Pretend that hardware has received 'A'.
     */
    UART_SimulateReceive('A');
    
    char ch = UART_ReceiveChar(); //byte in data variable is copied into ch
    printf("Received = %c\n", ch);

    UART_SendString("HELLO\n");
    printf("String transmitted successfully\n\n\n");
  

     /* ================= SPI ================= */
    printf("SPI:\n");
    SPI_Init();
    printf("SPI Initialized in Master Mode\n");
    
     //Load data that the virtual slave will send to master.
     
    SPI_LoadSlaveData(0x3C); //0x3C send master

    SPI_SelectSlave();
    printf("Slave Selected\n");

    /*
      Master sends 0xA5.
      Slave sends 0x3C.
     */

    unsigned char receive= SPI_Transfer(0xA5); 

    printf("master received:0x%X\n",receive);
    printf("slave receive:0x%X\n",SPI_SLAVE_DATA_REG);

    SPI_DeselectSlave();
    printf("Slave Deselected\n\n\n");



    /* ================= I2C ================= */
    printf("I2C:\n");
    I2C_init();
    printf("I2C initialization\n");
    I2C_Start();
    printf("start Condition Generated\n");

    unsigned char data;
    if(I2C_SendAddress(0x50)){

       printf("ACK Received\n");
       data=0XA5;
       I2C_WriteByte(0XA5);
       printf("Data Written: 0x%X\n",data);
       data=I2C_ReadByte();
       printf("Master received: 0x%X\n",data);

    }
    else
      {
        printf("NACK Received\n");
        printf("Slave Not Found\n");
    }


    I2C_Stop();
    printf("Stop condition Generated\n");


    return 0;
}