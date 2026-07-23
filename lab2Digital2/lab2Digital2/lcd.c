/*
 * lcd.c
 *
 * Implementacion de la libreria LCD en modo 8 bits, bus dividido
 * entre PORTD (D0-D5) y PORTB (D6, D7, RS, E).
 */

#define F_CPU 16000000UL

#include "lcd.h"
#include <util/delay.h>

// Escribe el byte completo (comando o dato) en las lineas D0-D7
// sin tocar RS, E, ni los bits de PORTD/PORTB usados por otros perifericos

static void LCD_write_bus(uint8_t value)
{
    // D0-D5 van directo a PD2..PD7
    // Se limpian los bits 2-7 de PORTD 
    // y se insertan los 6 bits bajos del dato corridos 2 posiciones.
    PORTD = (PORTD & 0x03) | ((value & 0x3F) << 2);

    // D6-D7 van a PB0-PB1
    // Se conservan RS (PB2), E (PB3) y el resto de PORTB.
    PORTB = (PORTB & 0xFC) | ((value >> 6) & 0x03);
}

// Genera el pulso de Enable (1 - 0) para que el LCD capture el dato
static void LCD_pulse_enable(void)
{
    PORTB |= (1 << PB3);   // E = 1
    _delay_us(1);          // el HD44780 pide minimo ~450ns en alto
    PORTB &= ~(1 << PB3);  // E = 0 (flanco de bajada = ejecuta)
    _delay_us(100);        // margen de sobra para comandos rapidos
}

void LCD_command(uint8_t cmd)
{
    PORTB &= ~(1 << PB2);  // RS = 0 - se interpreta como comando
    LCD_write_bus(cmd);
    LCD_pulse_enable();

    // Clear display y Return home tardan mucho mas
    if (cmd == 0x01 || cmd == 0x02) {
        _delay_ms(2);
    }
}

void LCD_data(uint8_t data)
{
    PORTB |= (1 << PB2);   // RS = 1 - se interpreta como dato (DDRAM/CGRAM)
    LCD_write_bus(data);
    LCD_pulse_enable();
}

void LCD_clear(void)
{
    LCD_command(0x01);
}

void LCD_gotoxy(uint8_t col, uint8_t row)
{
    uint8_t addr = (row == 0) ? LCD_ROW0_ADDR : LCD_ROW1_ADDR;
    addr += col;
    LCD_command(0x80 | addr); // Set DDRAM address
}

void LCD_print(const char *str)
{
    while (*str) {
        LCD_data((uint8_t)*str);
        str++;
    }
}

void LCD_init(void)
{
    // Configuracion de direccion de pines 
    // PD2..PD7 como salida. 
    DDRD |= 0xFC;              // bits 2-7 en 1, bits 0-1 sin modificar

    // PB0, PB1 (D6,D7), PB2 (RS) y PB3 (E) como salida
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB3);

    PORTB &= ~(1 << PB2);  // RS = 0
    PORTB &= ~(1 << PB3);  // E  = 0

    // Secuencia de inicializacion obligatoria (HD44780, modo 8 bits)
    // Se manda "Function Set" tres veces con delays especificos porque,
    // al encender, el LCD no sabe si el host habla en 4 u 8 bits; esta
    // secuencia lo fuerza a sincronizarse sin importar el estado inicial.
    _delay_ms(40);  // espera >15ms desde que Vcc llega a 4.5V 

    LCD_write_bus(0x30);   // Function set (8 bits) - intento 1
    LCD_pulse_enable();
    _delay_ms(5);           // requiere esperar >4.1ms

    LCD_write_bus(0x30);   // Function set (8 bits) - intento 2
    LCD_pulse_enable();
    _delay_us(150);         // requiere esperar >100us

    LCD_write_bus(0x30);   // Function set (8 bits) - intento 3
    LCD_pulse_enable();
    _delay_us(150);

    // A partir de aqui el LCD ya esta sincronizado en 8 bits,
    // se configura formalmente con los parametros deseados:
    LCD_command(0x38); // DL=1 (8 bits), N=1 (2 lineas), F=0 (5x7 puntos)
    LCD_command(0x08); // Display OFF, cursor OFF, blink OFF
    LCD_command(0x01); // Clear display
    LCD_command(0x06); // Entry mode: I/D=1 (incrementa), S=0 (sin shift)
    LCD_command(0x0C); // Display ON, cursor OFF, blink OFF
}
