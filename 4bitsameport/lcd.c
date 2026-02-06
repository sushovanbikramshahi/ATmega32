#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define LCD PORTA       // Data lines connected to PORTA (PA4–PA7)
#define RS 0            // RS pin on PA0
#define RW 1            // RW pin on PA1
#define EN 2            // EN pin on PA2

// Send command to LCD
void lcdcmd(unsigned char cmd)
{
    LCD = (LCD & 0x0F) | (cmd & 0xF0);   // high nibble
    PORTA &= ~(1<<RS);                   // RS=0
    PORTA &= ~(1<<RW);                   // RW=0
    PORTA |= (1<<EN);
    _delay_ms(1);
    PORTA &= ~(1<<EN);

    LCD = (LCD & 0x0F) | ((cmd<<4) & 0xF0); // low nibble
    PORTA &= ~(1<<RS);
    PORTA &= ~(1<<RW);
    PORTA |= (1<<EN);
    _delay_ms(1);
    PORTA &= ~(1<<EN);

    _delay_ms(2);
}

// Send data (character) to LCD
void lcddata(unsigned char data)
{
    LCD = (LCD & 0x0F) | (data & 0xF0);   // high nibble
    PORTA |= (1<<RS);                     // RS=1
    PORTA &= ~(1<<RW);                    // RW=0
    PORTA |= (1<<EN);
    _delay_ms(1);
    PORTA &= ~(1<<EN);

    LCD = (LCD & 0x0F) | ((data<<4) & 0xF0); // low nibble
    PORTA |= (1<<RS);
    PORTA &= ~(1<<RW);
    PORTA |= (1<<EN);
    _delay_ms(1);
    PORTA &= ~(1<<EN);

    _delay_ms(2);
}

// Initialize LCD in 4-bit mode
void lcd_init()
{
    DDRA = 0xFF;         // PORTA as output (data + control)
    PORTA &= ~(1<<EN);

    lcdcmd(0x33);        // Initialize sequence
    lcdcmd(0x32);        // Set to 4-bit mode
    lcdcmd(0x28);        // 4-bit, 2 lines, 5x7 dots
    lcdcmd(0x0C);        // Display ON, Cursor OFF
    lcdcmd(0x06);        // Entry mode (cursor moves right)
    lcdcmd(0x01);        // Clear display
    _delay_ms(2);
}

// Print string on LCD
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
    lcd_print("SHAHI");
    while(1);
    return 0;
}
