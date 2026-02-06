#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>


uint8_t seg_digits[10] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111  // 9
};

int main(void) {

    DDRC = 0xFF;
    PORTC = 0x00;

    while (1) {
        for (int i = 0; i < 10; i++) {
            PORTC = seg_digits[i]; 
            _delay_ms(1000);       
        }
    }
}