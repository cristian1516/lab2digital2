/*
 * lab2Digital2.c
 *
 * Created: 18/07/2026 20:46:13
 * Author : cristian palala
 */ 

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "lcd.h"
#include "uart.h"

// Inicializa el ADC:
//   REFS0=1        - referencia = AVcc (5V), la misma que alimenta
//                      al potenciometro, asi el rango 0-1023 mapea
//                      linealmente a 0-5V exactos.
//   ADPS2:0 = 111   - prescaler 128. Con F_CPU=16MHz da un reloj de
//                      ADC de 125kHz, dentro del rango recomendado
//                      (50-200kHz) para mantener la resolucion de 10 bits.
//   ADEN=1          - habilita el conversor.
static void ADC_init(void)
{
    ADMUX = (1 << REFS0);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

// Selecciona el canal (0-7), dispara una conversion y espera a que termine.
static uint16_t ADC_read(uint8_t channel)
{
    // Se limpian los bits MUX3:0 (bits 3-0 de ADMUX) 
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);

    ADCSRA |= (1 << ADSC);              // inicia conversion
    while (ADCSRA & (1 << ADSC)) {
        ; // espera a que ADSC vuelva a 0 (conversion terminada)
    }

    return ADC; // combina ADCL y ADCH automaticamente (uint16_t)
}

int main(void)
{
    char buffer[17];
    char uart_msg[24];
    int16_t counter = 0; // contador de la Parte 3, con signo 

    LCD_init();
    UART_init();
    ADC_init();

    LCD_clear();

    while (1) {
        uint16_t adc_pot1 = ADC_read(0);

        // Conversion a voltios sin usar punto flotante:
        // centivoltios = adc_val * 500 / 1023
        //   (500 = 5.00V expresado en centavos de voltio)
        // Se usa uint32_t en la multiplicacion para no desbordar
        // (1023 * 500 = 511,500 no cabe en 16 bits).
        uint32_t centivolts = ((uint32_t)adc_pot1 * 500UL) / 1023UL;
        uint8_t whole = centivolts / 100;
        uint8_t frac  = centivolts % 100;

        sprintf(buffer, "S1:%u.%02uV", whole, frac);
        LCD_gotoxy(0, 0);
        LCD_print("                "); // limpia la fila (16 espacios)
        LCD_gotoxy(0, 0);
        LCD_print(buffer);

        // Parte 2: POT2 - canal ADC1 (PC1), valor crudo
        uint16_t adc_pot2 = ADC_read(1);

        // Parte 3: revisar UART 
        // Se revisa ANTES de redibujar la fila 1, asi el contador que se
        // imprime ya refleja el caracter que acaba de llegar (si llega).
        if (UART_available()) {
            char c = UART_receiveChar(); // no bloquea: ya sabemos que hay dato
            if (c == '+') {
                counter++;
            } else if (c == '-') {
                counter--;
            }
            // cualquier otro caracter se ignora
        }

        // S2 (decimal 0-1023) y S3 (contador) comparten la fila 1.
        // Se usa %-4d para que S2 siempre ocupe 4 espacios (alineado a la
        // izquierda) y asi S3 no se recorra cuando S2 cambia de 3 a 4 d?gitos.
        sprintf(buffer, "S2:%-4u S3:%d", adc_pot2, counter);
        LCD_gotoxy(0, 1);
        LCD_print("                "); // limpia la fila
        LCD_gotoxy(0, 1);
        LCD_print(buffer);

        // Envio de lecturas por UART
        sprintf(uart_msg, "POT1:%u,POT2:%u\r\n", adc_pot1, adc_pot2);
        UART_sendString(uart_msg);

        _delay_ms(200); // refresco de pantalla
    }
}