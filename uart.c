#include "uart.h"
#include "uart_register.h"

void UART_INIT(void){

    //Reset registers
    UART_BAUD_REGISTER=9600;
    UART_SHIFT_REGISTER=0;
    UART_TX_REGISTER=0; 
    UART_RX_REGISTER=0; 
    UART_STATUS_REGISTER=0;                                                                
    UART_CONTROL_REGISTER=0;
    
    //Enable Uart
    UART_CONTROL_REGISTER |= (1 << UART_ENABLE_BIT);

    //Transmitter initially ready 
    UART_STATUS_REGISTER |= (1 << TX_READY_BIT);
    UART_STATUS_REGISTER |= (1 << TX_EMPTY_BIT);
}

void UART_SendChar(char data){

    // Wait until transmitter is ready
    while(!(UART_STATUS_REGISTER & (1<<TX_EMPTY_BIT))) 
    {
      //Polling
    }

    //CPU writes data to TX register
    UART_TX_REGISTER=data;
    
     //Hardware moves data to shift register
    UART_SHIFT_REGISTER=UART_TX_REGISTER;

    //Transmitter becomes busy
    UART_STATUS_REGISTER &= ~(1<<TX_EMPTY_BIT);
    
     /*
     Simulation:
     Transmission is considered complete.
     In real hardware, the UART hardware
     shifts the bits out serially.
     */

    UART_TX_REGISTER=0; //TX REG is empty again

    UART_STATUS_REGISTER=UART_STATUS_REGISTER |(1<<TX_EMPTY_BIT); 

    //SHIFT REGISTER IS EMPTY 
    UART_SHIFT_REGISTER=0; 

    //transmission complete
    UART_STATUS_REGISTER=UART_STATUS_REGISTER | (1<<TX_COMPLETE_BIT);  

}
void UART_SendString(const char *str){   
    while(*str!= '\0'){
        UART_SendChar(*str);  
        str++;  
    }
}
void UART_SimulateReceive(char data){
    UART_RX_REGISTER=data; //receives serial bits from rx pin

    UART_STATUS_REGISTER |= (1<<RX_FULL_BIT); //SET RX FULL BIT 
                                                
}
char UART_ReceiveChar(void){

    //WAIT until receiver has data
    while(!(UART_STATUS_REGISTER &(1<<RX_FULL_BIT))){
        
        //polling
    }
    char data=UART_RX_REGISTER;
    UART_RX_REGISTER=0;  //makes rx reg 0 indicating byte has stored by cpu
    UART_STATUS_REGISTER &= ~(1<<RX_FULL_BIT); //clears RX FULL BIT
    return data;
}
