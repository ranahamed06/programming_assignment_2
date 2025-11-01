// PIC16F877A Configuration Bits
#pragma config FOSC = XT        
#pragma config WDTE = OFF      
#pragma config PWRTE = OFF      
#pragma config BOREN = ON       
#pragma config LVP = ON         
#pragma config CPD = OFF        
#pragma config WRT = OFF        
#pragma config CP = OFF         

#define _XTAL_FREQ 4000000      

#include <xc.h>

// Define LED pins on PORTA
#define YELLOW_LED  PORTAbits.RA0   // Yellow LED on RA0
#define RED_LED     PORTAbits.RA1   // Red LED on RA1
#define GREEN_LED   PORTAbits.RA2   // Green LED on RA2

void main(void) {
    // 7-segment patterns for common cathode display (0-9)
    unsigned char segments[10] = {
        0x3F,  // 0: segments A,B,C,D,E,F
        0x06,  // 1: segments B,C
        0x5B,  // C2: segments A,B,D,E,G
        0x4F,  // 3: segments A,B,C,D,G
        0x66,  // 4: segments B,C,F,G
        0x6D,  // 5: segments A,C,D,F,G
        0x7D,  // 6: segments A,C,D,E,F,G
        0x07,  // 7: segments A,B,C
        0x7F,  // 8: segments A,B,C,D,E,F,G
        0x6F   // 9: segments A,B,C,D,F,G
    };
    
    signed char i;  // Counter variable
    
    // Configure ports
    TRISD = 0x00;      // Set PORTD as output (7-segment)
    TRISA = 0x00;      // Set PORTA as output (LEDs)
    ADCON1 = 0x06;     // Configure PORTA as digital I/O
    
    // Initialize outputs
    PORTD = 0x00;
    PORTA = 0x00;
    
    while(1) {
        // Count up from 0 to 9
        for(i = 0; i <= 9; i++) {
            PORTD = segments[i];  // Display number on 7-segment
            
            // Control LEDs based on number value
            if(i < 4) {
                // Green LED on, others off (0, 1, 2, 3)
                GREEN_LED = 1;
                YELLOW_LED = 0;
                RED_LED = 0;
            }
            else if(i >= 4 && i <= 6) {
                // Yellow LED on, others off (4, 5, 6)
                GREEN_LED = 0;
                YELLOW_LED = 1;
                RED_LED = 0;
            }
            else {  // i > 6
                // Red LED on, others off (7, 8, 9)
                GREEN_LED = 0;
                YELLOW_LED = 0;
                RED_LED = 1;
            }
            
            __delay_ms(700);  // 700ms delay
        }
        
        // Count down from 9 to 0
        for(i = 9; i >= 0; i--) {
            PORTD = segments[i];  // Display number on 7-segment
            
            // Control LEDs based on number value
            if(i < 4) {
                // Green LED on, others off (0, 1, 2, 3)
                GREEN_LED = 1;
                YELLOW_LED = 0;
                RED_LED = 0;
            }
            else if(i >= 4 && i <= 6) {
                // Yellow LED on, others off (4, 5, 6)
                GREEN_LED = 0;
                YELLOW_LED = 1;
                RED_LED = 0;
            }
            else {  // i > 6
                // Red LED on, others off (7, 8, 9)
                GREEN_LED = 0;
                YELLOW_LED = 0;
                RED_LED = 1;
            }
            
            __delay_ms(700);  // 700ms delay
        }
    }
    
    return;
}