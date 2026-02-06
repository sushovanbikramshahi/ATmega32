#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define LCD PORTA
#define EN 7
#define RW 6
#define RS 5

void lcdcmd(unsigned char cmd);
void lcddata(unsigned char data);
void lcd_init();
void lcd_print(char* str);

void lcdcmd(unsigned char cmd)
{
    PORTD &= ~(1<<RS);   // RS=0
    PORTD &= ~(1<<RW);   // RW=0
    LCD = cmd;           // send command
    PORTD |= (1<<EN);
    _delay_ms(1);
    PORTD &= ~(1<<EN);
    _delay_ms(2);
}

void lcddata(unsigned char data)
{
    PORTD |= (1<<RS);    // RS=1
    PORTD &= ~(1<<RW);   // RW=0
    LCD = data;          // send data
    PORTD |= (1<<EN);
    _delay_ms(1);
    PORTD &= ~(1<<EN);
    _delay_ms(2);
}

void lcd_init()
{
    DDRA = 0xFF;         // PORTA output
    DDRD = 0xFF;         // PORTD output
    PORTD &= ~(1<<EN);

    lcdcmd(0x38);        // 8-bit, 2 lines
    lcdcmd(0x0C);        // Display ON, Cursor OFF
    lcdcmd(0x06);        // Entry mode
    lcdcmd(0x01);        // Clear display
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
