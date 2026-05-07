#ifndef TIMER_H
#define TIMER_H
 
#include <xc.h>
#include <stdint.h>
  
extern volatile uint16_t g_timer_seconds;
extern volatile uint8_t  g_timer_tick;   
  
void    timer_init(void);
void    timer_start(void);
void    timer_stop(void);
void    timer_reset(void);
void    timer_add30(void);
uint8_t timer_expired(void);
 
// ---- Inline helpers --------------------------------------------- 
static inline uint8_t timer_get_minutes(void)
{
    return (uint8_t)(g_timer_seconds / 60);
}
static inline uint8_t timer_get_seconds(void)
{
    return (uint8_t)(g_timer_seconds % 60);
}
 
#endif  
