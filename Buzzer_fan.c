#include "Buzzer_fan.h"
#include "clcd.h"   
#include <xc.h>
 

void buzzer_fan_init(void)
{
    TRISCbits.TRISC1 = 0;
    TRISCbits.TRISC2 = 0;
    PORTCbits.RC1    = 0;
    PORTCbits.RC2    = 0;
}
 
void fan_on(void)     { PORTCbits.RC2 = 1; }
void fan_off(void)    { PORTCbits.RC2 = 0; }
 
void buzzer_on(void)  { PORTCbits.RC1 = 1; }
void buzzer_off(void) { PORTCbits.RC1 = 0; }


void buzzer_beep(void)
{
    PORTCbits.RC1 = 1;
    __delay_ms(1000);
    PORTCbits.RC1 = 0;
}