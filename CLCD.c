#include<xc.h>
#include"clcd.h"

#define _XTAL_FREQ 8000000

void clcd_write(const char byte, unsigned char mode)
{
    CLCD_RS = mode;
    CLCD_DATA_PORT = byte;
    
    CLCD_EN = HI;
    __delay_us(100);
    CLCD_EN = LOW;
    
     __delay_us(4100);
}

static void init_display_controller(void)
{
    //startup time for the clcd controller
     __delay_ms(30);
     
    //the clcd startup sequence
     clcd_write(EIGHT_BIT_MODE, INST_MODE);
     __delay_us(4100);
     clcd_write(EIGHT_BIT_MODE, INST_MODE);
     __delay_us(100);
     clcd_write(EIGHT_BIT_MODE, INST_MODE);
     __delay_us(1);
     
     clcd_write(TWO_LINES_5x8_8_BIT_MODE, INST_MODE);
     __delay_us(100);
     clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
     __delay_us(500);
     clcd_write(DISP_ON_CURSOR_OFF, INST_MODE);
     __delay_us(100);
}

void init_clcd(void)
{
    //selecting the clcd data port as output
    CLCD_DATA_DDR = 0x00;
    
    //setting the RS and EN lines as output
    CLCD_RS_DDR = 0;
    CLCD_EN_DDR = 0;
    
    //startup code for clcd initialization
    init_display_controller();
}

void clcd_putch(const char data, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    clcd_write(data, DATA_MODE);
}

void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    
    while(*str != '\0')
    {
        clcd_write(*str, DATA_MODE);
        str++;
    }
}