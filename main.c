#include "main.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "timer.h"
#include "Buzzer_fan.h"
#include "microwave.h"

#pragma config WDTE  = OFF
 
volatile ControlFlag_t control_flag = POWER_ON; // Global state
 
int main(void)
{
    // Hardware init 
    init_clcd();
    init_matrix_keypad();
    timer_init();
    buzzer_fan_init();
 
    control_flag = POWER_ON;
 
    while (1)
    {
        switch (control_flag)
        {
            case POWER_ON:
                power_on_screen();
                break;
 
            case MENU_SCREEN:
                menu_screen();
                break;
 
            case MICRO_MODE_SCREEN:
                micro_mode();
                control_flag = MENU_SCREEN;
                break;
 
            case GRILL_MODE_SCREEN:
                grill_mode();
                control_flag = MENU_SCREEN;
                break;
 
            case CONVECTION_MODE_SCREEN:
                convection_mode();
                control_flag = MENU_SCREEN;
                break;
 
            case START_MODE_SCREEN:
                start_mode();
                control_flag = MENU_SCREEN;
                break;
 
            default:
                control_flag = MENU_SCREEN;
                break;
        }
    }
 
    return 0;
}