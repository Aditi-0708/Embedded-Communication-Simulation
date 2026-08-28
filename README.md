# Embedded Communication Simulation

A C-based software simulation of fundamental embedded peripherals and communication protocols using register-level programming concepts.

## 📌 Overview

This project simulates GPIO, UART, SPI, and I²C peripherals in C without requiring physical microcontroller hardware.

The project uses simulated hardware registers to demonstrate how embedded peripheral drivers interact with control, status, data, and address registers.

## 🔧 Modules Implemented
```text

| Module   | Features                                                                  |
|----------|---------------------------------------------------------------------------|
| GPIO     | Pin direction, digital write, read and toggle                             |
| UART     | Initialization, character transmission, reception and string transmission |
| SPI      | Master/slave communication and full-duplex data transfer                  |
| I²C      | Start/Stop conditions, addressing, ACK/NACK, read/write operations        |
| Registers| Simulated control, status, data and address registers                     

## 🧠 Concepts Demonstrated

- Embedded C
- Register-level programming
- Bit manipulation
- Bitwise operators
- Peripheral driver development
- Control and status registers
- Polling
- Master-slave communication
- Full-duplex SPI communication
- UART transmission and reception
- I²C ACK/NACK mechanism

## 📂 Project Structure

```text
Embedded-Communication-Simulation/
│
├── main.c
│
├── gpio.c
├── gpio.h
├── register.c
├── register.h
│
├── uart.c
├── uart.h
├── uart_register.c
├── uart_register.h
│
├── spi.c
├── spi.h
├── spi_register.c
├── spi_register.h
│
├── i2c.c
├── i2c.h
├── i2c_register.c
└── i2c_register.h
```
````markdown
## ▶️ Example Output

```text
GPIO:       
DDRA=0
PORTA=0
After configuring pin as ip or op: 
DDRA=0x28
After write: 
PORTA=0x28
PINA=0x00
after toggle: 
PORTA=0x20

UART:
Baud Rate: 9600
Status Register: 5
Control Register: 1
UART Initialized
character transmitted: A
Received = A
String transmitted successfully

SPI:
SPI Initialized in Master Mode
Slave Selected
master received:0x3C
slave receive:0xA5
Slave Deselected

I2C:
I2C initialization
start Condition Generated
ACK Received
Data Written: 0xA5
Master received: 0xA5
Stop condition Generated

```

⚠️ Note
This project is a software simulation intended to demonstrate embedded peripheral and communication concepts. It does not communicate with physical GPIO, UART, SPI, or I²C hardware.

## 👩‍💻 Author

Aditi Darade

