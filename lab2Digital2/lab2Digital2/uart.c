/*
 * uart.c
 * Implementacion de la libreria UART sobre el modulo USART0.
 */

#define F_CPU 16000000UL

#include "uart.h"

void UART_init(void)
{
    // Formula para modo asincronico normal (U2X0=0):
    // UBRR = F_CPU / (16 * BAUD) - 1
    uint16_t ubrr = (F_CPU / (16UL * UART_BAUD)) - 1;

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr);

    UCSR0B = (1 << RXEN0) | (1 << TXEN0);   // habilita RX y TX
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // 8 bits de datos, 1 stop, sin paridad
}

void UART_sendChar(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) {
        ; // espera a que el buffer de transmision este vacio
    }
    UDR0 = c;
}

void UART_sendString(const char *str)
{
    while (*str) {
        UART_sendChar(*str);
        str++;
    }
}

uint8_t UART_available(void)
{
    return (UCSR0A & (1 << RXC0)) ? 1 : 0;
}

char UART_receiveChar(void)
{
    while (!(UCSR0A & (1 << RXC0))) {
        ; // espera a que llegue un byte
    }
    return UDR0;
}
