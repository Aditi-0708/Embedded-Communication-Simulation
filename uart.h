#ifndef UART_H
#define UART_H
#include "uart_register.h"

//status Register bits
#define TX_READY_BIT        0
#define RX_READY_BIT        1
#define TX_EMPTY_BIT        2                                 
#define RX_FULL_BIT         3                                
#define TX_COMPLETE_BIT     4 

//control Register bits
#define  UART_ENABLE_BIT  0

//Control Register Bits
void UART_INIT(void);
void UART_SendChar(char data);  
char UART_ReceiveChar(void);   
void UART_SendString(const char *str); 

// Simulation helper
void UART_SimulateReceive(char data);

#endif