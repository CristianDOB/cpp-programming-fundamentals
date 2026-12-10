#include <xc.h>

// Configuration bits for PIC18F45K20
#pragma config FOSC = INTIO67  // Internal oscillator block
#pragma config WDTEN = OFF     // Watchdog Timer disabled
#pragma config LVP = OFF       // Single-Supply ICSP disabled

void main(void) {
    // On PIC18F45K20, RB0/AN12 starts in analog mode; set it to digital I/O
    ANSELHbits.ANS12 = 0;

    // Configure RB0 (SW1 button) as input (1 = Input)
    TRISBbits.TRISB0 = 1;

    // Configure RD0 (LED 0) as output (0 = Output) and start OFF
    TRISDbits.TRISD0 = 0;
    LATDbits.LATD0 = 0;

    while (1) {
        // SW1 is active-low: 0 when pressed, 1 when released
        if (PORTBbits.RB0 == 0) {
            LATDbits.LATD0 = 1;  // Turn LED 0 ON
        } else {
            LATDbits.LATD0 = 0;  // Turn LED 0 OFF
        }
    }
}
