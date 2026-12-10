#include <xc.h>

// Configuration bits for PIC18F45K20
#pragma config FOSC = INTIO67  // Internal oscillator block, RA6/RA7 as I/O
#pragma config WDTEN = OFF     // Watchdog Timer disabled
#pragma config LVP = OFF       // Single-Supply ICSP disabled

#define _XTAL_FREQ 1000000  // Default internal oscillator frequency (1 MHz)

void main(void) {
    // Configure RD0 (LED 0 on the 44-Pin Demo Board) as output
    TRISDbits.TRISD0 = 0;
    LATDbits.LATD0 = 0;

    while (1) {
        LATDbits.LATD0 = ~LATDbits.LATD0;  // Toggle LED 0
        __delay_ms(500);                   // Wait 500 ms
    }
}
