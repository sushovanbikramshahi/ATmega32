#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>

/* LCD definitions */
#define LCD_PORT PORTC
#define LCD_DDR  DDRC
#define RS PC0
#define EN PC1

/* DHT22 */
#define DHT_PORT PORTA
#define DHT_DDR  DDRA
#define DHT_PIN  PINA
#define DHT_DATA PA0

/* ---------- LCD FUNCTIONS ---------- */

void lcd_cmd(unsigned char cmd)
{
    LCD_PORT = (LCD_PORT & 0x0F) | (cmd & 0xF0);
    LCD_PORT &= ~(1 << RS);
    LCD_PORT |= (1 << EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << EN);
    _delay_us(200);

    LCD_PORT = (LCD_PORT & 0x0F) | (cmd << 4);
    LCD_PORT &= ~(1 << RS);
    LCD_PORT |= (1 << EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << EN);
    _delay_ms(2);
}

void lcd_data(unsigned char data)
{
    LCD_PORT = (LCD_PORT & 0x0F) | (data & 0xF0);
    LCD_PORT |= (1 << RS);
    LCD_PORT |= (1 << EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << EN);

    LCD_PORT = (LCD_PORT & 0x0F) | (data << 4);
    LCD_PORT |= (1 << RS);
    LCD_PORT |= (1 << EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << EN);
    _delay_ms(2);
}

void lcd_string(char *str)
{
    while (*str)
        lcd_data(*str++);
}

void lcd_init(void)
{
    LCD_DDR = 0xFF;

    _delay_ms(20);
    lcd_cmd(0x33);
    lcd_cmd(0x32);
    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x01);
}

/* ---------- DHT22 FUNCTIONS ---------- */

uint8_t dht_read(uint16_t *temperature, uint16_t *humidity)
{
    uint8_t data[5] = {0};
    uint8_t i, j;

    /* Start signal */
    DHT_DDR |= (1 << DHT_DATA);
    DHT_PORT &= ~(1 << DHT_DATA);
    _delay_ms(2);
    DHT_PORT |= (1 << DHT_DATA);
    DHT_DDR &= ~(1 << DHT_DATA);

    _delay_us(40);

    if (DHT_PIN & (1 << DHT_DATA)) return 1;
    _delay_us(80);
    if (!(DHT_PIN & (1 << DHT_DATA))) return 2;
    _delay_us(80);

    /* Read 40 bits */
    for (j = 0; j < 5; j++)
    {
        for (i = 0; i < 8; i++)
        {
            while (!(DHT_PIN & (1 << DHT_DATA)));
            _delay_us(30);

            if (DHT_PIN & (1 << DHT_DATA))
                data[j] = (data[j] << 1) | 1;
            else
                data[j] = (data[j] << 1);

            while (DHT_PIN & (1 << DHT_DATA));
        }
    }

    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
        return 3;

    *humidity = (data[0] << 8) | data[1];
    *temperature = (data[2] << 8) | data[3];

    return 0;
}

/* ---------- MAIN ---------- */

int main(void)
{
    uint16_t temp, hum;
    char buffer[16];

    lcd_init();

    while (1)
    {
        if (dht_read(&temp, &hum) == 0)
        {
            lcd_cmd(0x01);

            lcd_cmd(0x80);
            lcd_string("Temp: ");
            itoa(temp / 10, buffer, 10);
            lcd_string(buffer);
            lcd_data('.');
            lcd_data((temp % 10) + '0');
            lcd_data(223); // degree symbol
            lcd_data('C');

            lcd_cmd(0xC0);
            lcd_string("Hum: ");
            itoa(hum / 10, buffer, 10);
            lcd_string(buffer);
            lcd_data('.');
            lcd_data((hum % 10) + '0');
            lcd_data('%');
        }
        else
        {
            lcd_cmd(0x01);
            lcd_string("DHT ERROR");
        }

        _delay_ms(2000);
    }
}
