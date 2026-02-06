#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>


int main(void)
{
DDRB |= (1<<PB3);
TCCR0 = (1<<WGM00) | (1<<WGM01) | (1<<COM01) | (1<<CS01) | (1<<CS00);

while(1)
{
 OCR0=64;
_delay_ms(2000);

OCR0=127;
_delay_ms(2000);

OCR0=255;
_delay_ms(2000);
 
}
}