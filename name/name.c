#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>

// Segment patterns (gfedcba) for common cathode
#define SEG_S 0b01101101   // S = a, f, g, c, d
#define SEG_U 0b00111110   // U = b, c, d, e, f

// Sequence for SUSU
uint8_t word[4] = {SEG_S, SEG_U, SEG_S, SEG_U};

int main(void) {
    DDRC = 0xFF;  

    while (1) {
        for (int d = 0; d < 4; d++) {
            PORTC = word[d];   // Show one letter
            _delay_ms(1000);   // Hold for 1 second
        }
    }
}
