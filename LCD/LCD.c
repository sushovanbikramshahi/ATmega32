#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

#define LCD_DATA PORTA
#define LCD_CTRL PORTB

#define RS PB0
#define EN PB1

void lcd_cmd(unsigned char cmd)
{
	LCD_DATA = cmd & 0xF0;
	LCD_CTRL &= ~(1 << RS);
<< EN);
	_delay_us(1);
	LCD_CTRL &= ~(1 << EN);
	_delay_ms(2);
	
	LCD_DATA = cmd << 4;
	LCD_CTRL |= (1 << EN);
	_delay_us(1);
	LCD_CTRL &= ~(1 << EN);
	_delay_ms(2);
}

void lcd_data(unsigned char data)
{
	LCD_DATA = data & 0xF0;
	LCD_CTRL |= (1 << RS);
	LCD_CTRL |= (1 << EN);
	_delay_us(1);
	LCD_CTRL &= ~(1 << EN);
	_delay_ms(2);
	
	LCD_DATA = data << 4;
	LCD_CTRL |= (1 << EN);
	_delay_us(1);
	LCD_CTRL &= ~(1 << EN);
	_delay_ms(2);



d lcd_init(void)
{
	DDRA = 0xF0;
	DDRB |= (1 << RS) | (1 << EN);
	
	_delay_ms(20);
	
	lcd_cmd(0x33);
	lcd_cmd(0x32);
	lcd_cmd(0x28);
	lcd_cmd(0x0C);
	lcd_cmd(0x01);
}

int main(void)
{
	lcd_init();
	
	lcd_data('H');
	lcd_data('E');
	lcd_data('L');
	lcd_data('L');
	lcd_data('O');
	lcd_data(' ');
	lcd_data('W');
	lcd_data('O');
	lcd_data('R');
	lcd_data('L');
	lcd_data('D');
	
	while(1);
}