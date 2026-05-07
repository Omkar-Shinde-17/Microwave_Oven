#ifndef CLCD_H
#define CLCD_H
 
#define CLCD_DATA_PORT  PORTD
#define CLCD_DATA_DDR   TRISD
 
#define CLCD_RS         RE2
#define CLCD_EN         RE1
 
#define _XTAL_FREQ 8000000
 
#define CLCD_RS_DDR     TRISE2
#define CLCD_EN_DDR     TRISE1
 
#define INST_MODE  0
#define DATA_MODE  1
 
#define HI         1
#define LOW        0
 
/* 16x4 LCD - 4 lines */
#define LINE1(X)   (0x80 + X)
#define LINE2(X)   (0xC0 + X)
#define LINE3(X)   (0x90 + X)
#define LINE4(X)   (0xD0 + X)
 
#define EIGHT_BIT_MODE             0x33
#define TWO_LINES_5x8_8_BIT_MODE   0x38
#define CLEAR_DISP_SCREEN          0x01
#define DISP_ON_CURSOR_OFF         0x0C
 
void init_clcd(void);
void clcd_putch(const char data, unsigned char addr);
void clcd_print(const char *str, unsigned char addr);
void clcd_write(const char byte, unsigned char mode);
 
#endif
 