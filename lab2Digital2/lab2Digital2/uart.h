/*
 * uart.h
 *
 * Libreria UART (USART0) para ATmega328PB 
 */

#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <stdint.h>

#define UART_BAUD 9600UL

void UART_init(void);
void UART_sendChar(char c);
void UART_sendString(const char *str);
char UART_receiveChar(void);
uint8_t UART_available(void); // 1 si hay un byte recibido sin leer

#endif /* UART_H_ */
