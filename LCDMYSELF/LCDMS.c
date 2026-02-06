#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

#define LCD PORTA 
#define EN 7
#define RW 6
#define RS 5

void lcdcmd(unsigned char cmd)
{
    PORTD &= ~(1<<RS);
    PORTD &= ~(1<<RW);
    LCD = cmd & 0xF0;          // high nibble
    PORTD |= (1<<EN);
    _delay_ms(1);
    PORTD &= ~(1<<EN);

    LCD = (cmd << 4) & 0xF0;   // low nibble
    PORTD |= (1<<EN);
    _delay_ms(1);
    PORTD &= ~(1<<EN);
}

void lcddata(unsigned char data)
{
    PORTD |= (1<<RS);
    PORTD &= ~(1<<RW);
    LCD = data & 0xF0;         // high nibble
    PORTD |= (1<<EN);
    _delay_ms(1);
    PORTD &= ~(1<<EN);

    LCD = (data << 4) & 0xF0;  // low nibble
    PORTD |= (1<<EN);
    _delay_ms(1);
    PORTD &= ~(1<<EN);
}

void lcd_init()
{
    DDRA = 0xFF;
    DDRD = 0xFF;
    PORTD &= ~(1<<EN);

    lcdcmd(0x33);
    lcdcmd(0x32);
    lcdcmd(0x28);
    lcdcmd(0x0E);
    lcdcmd(0x01);
    _delay_ms(2);
}

void lcd_print(char* str)
{
    unsigned char i = 0;
    while(str[i] != 0)
    {
        lcddata(str[i]);
        i++;
    }
}

int main(void)
{
    lcd_init();
    lcd_print("SUSHOVAN SHAHI");
    while(1);
    return 0;
}

