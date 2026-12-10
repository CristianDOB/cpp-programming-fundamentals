#include <stdint.h>
#include <xc.h>

// Configuration bits for PIC18F45K20
#pragma config FOSC = INTIO67  // Internal oscillator block (1 MHz default)
#pragma config WDTEN = OFF     // Watchdog Timer disabled
#pragma config LVP = OFF       // Single-Supply ICSP disabled

#define _XTAL_FREQ 1000000

static void adc_init(void) {
    TRISAbits.TRISA0 = 1;  // Set RA0 (RP1 potentiometer) as input
    ANSELbits.ANS0 = 1;    // Enable analog mode on AN0

    ADCON1 = 0x00;         // Voltage references: Vdd (3.3V) and Vss (GND)
    ADCON2 = 0b10010000;   // Right-justified, 4 TAD acq time, Fosc/2 clock
    ADCON0 = 0b00000001;   // Select channel AN0 and turn ADC ON (ADON = 1)
}

static uint16_t adc_read(void) {
    ADCON0bits.GO_nDONE = 1;         // Start conversion
    while (ADCON0bits.GO_nDONE) {    // Wait for conversion to finish
    }
    return ((uint16_t)ADRESH << 8) | ADRESL;  // Combine 10-bit result (0..1023)
}

void main(void) {
    adc_init();

    // Configure all 8 PORTD pins (LEDs 0..7) as outputs and start OFF
    TRISD = 0x00;
    LATD = 0x00;

    while (1) {
        uint16_t value = adc_read();

        // Map 0..1023 to 0..8 LEDs (with small <32 deadzone so all turn OFF)
        uint8_t ledsOn = (value < 32) ? 0 : (uint8_t)((value >> 7) + 1);

        // Turn on 'ledsOn' bits from right to left (e.g. 3 -> 0b00000111)
        LATD = (uint8_t)((1U << ledsOn) - 1U);

        __delay_ms(20);
    }
}
