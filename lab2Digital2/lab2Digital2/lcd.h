/*
 * lcd.h
 *
 * Libreria para pantalla LCD Hitachi HD44780, modo 8 bits.
 * MAPEO DE PINES:
 *  LCD D0 - PD2      LCD D6 - PB0
 *  LCD D1 - PD3      LCD D7 - PB1
 *  LCD D2 - PD4      LCD RS - PB2
 *  LCD D3 - PD5      LCD E  - PB3
 *  LCD D4 - PD6      LCD RW - GND 
 *  LCD D5 - PD7
 */

#ifndef LCD_H_
#define LCD_H_

#include <avr/io.h>
#include <stdint.h>

#define LCD_ROW0_ADDR   0x00   // Direccion DDRAM inicio fila 0
#define LCD_ROW1_ADDR   0x40   // Direccion DDRAM inicio fila 1

void LCD_init(void);
void LCD_command(uint8_t cmd);
void LCD_data(uint8_t data);
void LCD_clear(void);
void LCD_gotoxy(uint8_t col, uint8_t row);
void LCD_print(const char *str);

#endif /* LCD_H_ */
