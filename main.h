#ifndef MAIN_H
#define MAIN_H
 
#include <xc.h>
#include <stdint.h>
 
/* ---- Control Flag States ---------------------------------------- */
typedef enum
{
    POWER_ON               = 0,
    MENU_SCREEN            = 1,
    MICRO_MODE_SCREEN      = 2,
    GRILL_MODE_SCREEN      = 3,
    CONVECTION_MODE_SCREEN = 4,
    START_MODE_SCREEN      = 5
} ControlFlag_t;
 
extern volatile ControlFlag_t control_flag;
 
#endif 