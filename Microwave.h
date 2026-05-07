#ifndef MICROWAVE_H
#define MICROWAVE_H
 
#include <stdint.h>
 
/* ---- Screen / mode entry-points --------------------------------- */
void power_on_screen(void);
void menu_screen(void);
 
void micro_mode(void);
void grill_mode(void);
void convection_mode(void);
void start_mode(void);
 
/* ---- Shared helpers --------------------------------------------- */
void display_time(uint16_t seconds, unsigned char lcd_addr);
void set_time_screen(uint16_t *out_seconds);
 
#endif 