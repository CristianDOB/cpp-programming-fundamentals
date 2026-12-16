#include <stdint.h>
#include <stdio.h>
#include <xc.h>

// Configuration bits for PIC18F45K20
#pragma config FOSC = INTIO67  // Internal oscillator block (1 MHz default)
#pragma config WDTEN = OFF     // Watchdog Timer disabled
#pragma config LVP = OFF       // Single-Supply ICSP disabled

#define _XTAL_FREQ 1000000

static void uart_init(void) {
    // EUSART pins: RC6 (TX) and RC7 (RX) must have TRIS bits set to 1
    TRISCbits.TRISC6 = 1;
    TRISCbits.TRISC7 = 1;

    // 9600 baud at 1 MHz: BRGH = 1, BRG16 = 1, SPBRG = 25 (0.16% error)
    TXSTA = 0b00100100;    // TXEN = 1, BRGH = 1, SYNC = 0 (async)
    RCSTA = 0b10010000;    // SPEN = 1, CREN = 1
    BAUDCON = 0b00001000;  // BRG16 = 1
    SPBRGH = 0;
    SPBRG = 25;
}

static void uart_write_char(char c) {
    while (!TXSTAbits.TRMT) {  // Wait until transmit shift register is empty
    }
    TXREG = (uint8_t)c;
}

static void uart_write_str(const char* str) {
    while (*str != '\0') {
        uart_write_char(*str++);
    }
}

static void adc_init(void) {
    TRISAbits.TRISA0 = 1;  // RA0 (RP1 potentiometer) as input
    ANSELbits.ANS0 = 1;    // Analog mode on AN0

    ADCON1 = 0x00;         // References: Vdd (3.3V) and Vss (GND)
    ADCON2 = 0b10010000;   // Right-justified, 4 TAD, Fosc/2
    ADCON0 = 0b00000001;   // Select AN0, ADC ON
}

static uint16_t adc_read(void) {
    ADCON0bits.GO_nDONE = 1;
    while (ADCON0bits.GO_nDONE) {
    }
    return ((uint16_t)ADRESH << 8) | ADRESL;
}

void main(void) {
    uart_init();
    adc_init();

    // Configure RB0 (SW1 button) as digital input
    ANSELHbits.ANS12 = 0;
    TRISBbits.TRISB0 = 1;

    // Configure PORTD (LEDs 0..7) as outputs
    TRISD = 0x00;
    LATD = 0x00;

    char line[64];

    while (1) {
        uint16_t adc = adc_rvead();

        // Update LED bar on PORTD
        uint8_t ledsOn = (adc < 32) ? 0 : (uint8_t)((adc >> 7) + 1);
        LATD = (uint8_t)((1U << ledsOn) - 1U);

        // Convert 0..1023 to millivolts (0..3300 mV) using integer math
        uint32_t mv = ((uint32_t)adc * 3300UL) / 1023UL;
        uint16_t volts = (uint16_t)(mv / 1000UL);
        uint16_t centi = (uint16_t)((mv % 1000UL) / 10UL);

        const char* btn = (PORTBbits.RB0 == 0) ? "PRESSED" : "RELEASED";

        sprintf(line, "ADC: %4u | Voltage: %u.%02u V | Button: %s\n", adc,
                volts, centi, btn);
        uart_write_str(line);

        __delay_ms(250);
    }
}
