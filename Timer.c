#include "timer.h"
#include "clcd.h"   
#include <xc.h>
 
#define TMR1H_RELOAD  0x9E
#define TMR1L_RELOAD  0x58
 
volatile uint16_t g_timer_seconds = 0;
volatile uint8_t  g_timer_tick    = 0;
 
static volatile uint8_t s_100ms = 0;
static volatile uint8_t s_run   = 0;
 
// ---- Timer1 ISR ------------------------------------------------- 
void __interrupt() ISR(void)
{
    if (PIR1bits.TMR1IF)
    {
        PIR1bits.TMR1IF = 0;
        TMR1H = TMR1H_RELOAD;
        TMR1L = TMR1L_RELOAD;
 
        if (s_run)
        {
            if (++s_100ms >= 10)
            {
                s_100ms      = 0;
                g_timer_tick = 1;
                if (g_timer_seconds > 0)
                    g_timer_seconds--;
            }
        }
    }
}
 
// ---- API --------------------------------------------------------- 
void timer_init(void)
{
    T1CON           = 0x30; // 1:8 prescaler, internal, OFF 
    TMR1H           = TMR1H_RELOAD;
    TMR1L           = TMR1L_RELOAD;
    PIE1bits.TMR1IE = 1;
    PIR1bits.TMR1IF = 0;
    INTCONbits.PEIE = 1;
    INTCONbits.GIE  = 1;
}
 
void timer_start(void)
{
    s_run            = 1;
    T1CONbits.TMR1ON = 1;
}
 
void timer_stop(void)
{
    s_run            = 0;
    T1CONbits.TMR1ON = 0;
}
 
void timer_reset(void)
{
    timer_stop();
    g_timer_seconds = 0;
    s_100ms         = 0;
    g_timer_tick    = 0;
}
 
void timer_add30(void)
{
    g_timer_seconds += 30;
}
 
uint8_t timer_expired(void)
{
    return (g_timer_seconds == 0) ? 1 : 0;
}
