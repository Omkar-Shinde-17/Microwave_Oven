/*
 * microwave.c
 *
 * 16x4 LCD version.
 *
 * Screens:
 *   1. Power-on screen
 *   2. Menu screen       (all 4 items visible at once, direct select)
 *   3. Micro mode        (900W, set time, run)
 *   4. Grill mode        (set time, run)
 *   5. Convection mode   (set temp<=180, pre-heat 60s, run)
 *   6. Start/reheat      (fixed 30s, run)
 *
 * Button mapping
 * -------------------------------------------------------
 * Menu screen:
 *   SW1 = select Micro
 *   SW2 = select Grill
 *   SW3 = select Convection
 *   SW4 = select Start/Reheat
 *
 * set_time_screen (inside modes):
 *   SW4 = +1 min
 *   SW5 = +10 sec
 *   SW6 = confirm
 *
 * set_temperature_screen (convection only):
 *   SW4 = +10 deg C (max 180)
 *   SW6 = confirm
 *
 * run / operation screen:
 *   SW4 = +30 sec
 *   SW5 = pause
 *   SW6 = stop -> menu
 *
 * pause mode:
 *   SW4 = resume
 *   SW6 = stop -> menu
 * -------------------------------------------------------
 */
 
#include "microwave.h"
#include "main.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "timer.h"
#include "Buzzer_fan.h"
#include <xc.h>
 
static void run_operation_screen(void); //Forward declarations 
 
// Write "MM:SS" at given LCD DDRAM address 
void display_time(uint16_t seconds, unsigned char lcd_addr)
{
    uint8_t mm = (uint8_t)(seconds / 60);
    uint8_t ss = (uint8_t)(seconds % 60);
 
    clcd_write(lcd_addr, INST_MODE);
    clcd_write('0' + mm / 10, DATA_MODE);
    clcd_write('0' + mm % 10, DATA_MODE);
    clcd_write(':', DATA_MODE);
    clcd_write('0' + ss / 10, DATA_MODE);
    clcd_write('0' + ss % 10, DATA_MODE);
}
 
void set_time_screen(uint16_t *out_seconds)
{
    uint8_t       mm = 0, ss = 0;
    unsigned char key;
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
 
    clcd_print("Set Time        ", LINE1(0));
    clcd_print("SW4:+1min       ", LINE2(0));
    clcd_print("SW5:+10sec      ", LINE3(0));
    clcd_print("SW6:Confirm     ", LINE4(0));
 
    while (1)
    {
        display_time((uint16_t)(mm * 60u + ss), LINE4(12));
 
        key = read_matrix_keypad(STATE);
 
        if (key == SW4)
        {
            if (mm < 99) mm++;
        }
        else if (key == SW5)
        {
            ss += 10;
            if (ss >= 60)
            {
                ss = 0;
                if (mm < 99) mm++;
            }
        }
        else if (key == SW6)
        {
            break;
        }
    }
    *out_seconds = (uint16_t)(mm * 60u + ss);
}

static void run_operation_screen(void)
{
    typedef enum { RUN_MODE = 0, PAUSE_MODE } OpState_t;
    OpState_t     op_state = RUN_MODE;
    unsigned char key;
 
    clcd_print("                ", LINE2(0));
    clcd_print("SW4+30 SW5:Pause", LINE3(0));
    clcd_print("SW6:Stop        ", LINE4(0));
 
    fan_on();
    timer_start();
 
    while (1)
    {
        key = read_matrix_keypad(STATE);
 
        // Update time display on every 1-second tick 
        if (g_timer_tick)
        {
            g_timer_tick = 0;
            display_time(g_timer_seconds, LINE1(11));
 
            if (timer_expired())
            {
                timer_stop();
                fan_off();
                buzzer_beep();
                control_flag = MENU_SCREEN;
                return;
            }
        }
 
        if (op_state == RUN_MODE)
        {
            if (key == SW4)
            {
                timer_add30();
                display_time(g_timer_seconds, LINE1(11));
                clcd_print("+30s added      ", LINE2(0));
            }
            else if (key == SW5)
            {
                op_state = PAUSE_MODE;
                timer_stop();
                fan_off();
                clcd_print("** PAUSED **    ", LINE2(0));
            }
            else if (key == SW6)
            {
                timer_stop();
                timer_reset();
                fan_off();
                control_flag = MENU_SCREEN;
                return;
            }
        }
        else /* PAUSE_MODE */
        {
            if (key == SW4)
            {
                op_state = RUN_MODE;
                clcd_print("                ", LINE2(0));
                fan_on();
                timer_start();
            }
            else if (key == SW6)
            {
                timer_stop();
                timer_reset();
                fan_off();
                control_flag = MENU_SCREEN;
                return;
            }
        }
    }
}
 
/* ================================================================== */
/*  SCREEN 1 - POWER-ON                                               */
/* ================================================================== */
void power_on_screen(void)
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
 
    clcd_print("  MICROWAVE OVEN", LINE1(0));
    clcd_print("  Initialising  ", LINE2(0));
    clcd_print("                ", LINE3(0));
    clcd_print("  Please wait.. ", LINE4(0));
 
    __delay_ms(2000);
 
    control_flag = MENU_SCREEN;
}
 
void menu_screen(void)
{
    unsigned char key;
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
 
    clcd_print("1.Micro         ", LINE1(0));
    clcd_print("2.Grill         ", LINE2(0));
    clcd_print("3.Convection    ", LINE3(0));
    clcd_print("4.Start         ", LINE4(0));
 
    // Block here until user picks a mode 
    while (1)
    {
        key = read_matrix_keypad(STATE);
 
        if (key == SW1)
        {
            control_flag = MICRO_MODE_SCREEN;
            return;
        }
        else if (key == SW2)
        {
            control_flag = GRILL_MODE_SCREEN;
            return;
        }
        else if (key == SW3)
        {
            control_flag = CONVECTION_MODE_SCREEN;
            return;
        }
        else if (key == SW4)
        {
            control_flag = START_MODE_SCREEN;
            return;
        }
    }
}
 
/* ================================================================== */
/*  SCREEN 3 - MICRO MODE                                             */
/* ================================================================== */
void micro_mode(void)
{
    uint16_t seconds = 0;
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
    clcd_print("  MICRO MODE    ", LINE1(0));
    clcd_print("  Power: 900W   ", LINE2(0));
    clcd_print("                ", LINE3(0));
    clcd_print("                ", LINE4(0));
    __delay_ms(1000);
 
    set_time_screen(&seconds);
 
    if (seconds == 0)
    {
        control_flag = MENU_SCREEN;
        return;
    }
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
    clcd_print("Micro 900W  ", LINE1(0));
    display_time(seconds, LINE1(11));
 
    g_timer_seconds = seconds;
    run_operation_screen();
}
 
/* ================================================================== */
/*  SCREEN 4 - GRILL MODE                                             */
/* ================================================================== */
void grill_mode(void)
{
    uint16_t seconds = 0;
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
    clcd_print("  GRILL MODE    ", LINE1(0));
    clcd_print("                ", LINE2(0));
    clcd_print("                ", LINE3(0));
    clcd_print("                ", LINE4(0));
    __delay_ms(1000);
 
    set_time_screen(&seconds);
 
    if (seconds == 0)
    {
        control_flag = MENU_SCREEN;
        return;
    }
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
    clcd_print("Grill Mode  ", LINE1(0));
    display_time(seconds, LINE1(11));
 
    g_timer_seconds = seconds;
    run_operation_screen();
}
 
/* ================================================================== */
/*  SCREEN 5 - CONVECTION MODE                                        */
/* ================================================================== */
 
// SW4=+10 deg C (max 180), SW6=confirm 
static uint8_t set_temperature_screen(void)
{
    uint8_t       temp = 0;
    unsigned char key;
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
 
    clcd_print("Set Temp (<=180)", LINE1(0));
    clcd_print("                ", LINE2(0));
    clcd_print("SW4:+10 SW6:OK  ", LINE3(0));
    clcd_print("Temp:    C      ", LINE4(0));
 
    while (1)
    {
        clcd_write(LINE4(5), INST_MODE);
        clcd_write('0' + temp / 100,      DATA_MODE);
        clcd_write('0' + (temp%100) / 10, DATA_MODE);
        clcd_write('0' + temp % 10,       DATA_MODE);
 
        key = read_matrix_keypad(STATE);
        if (key == SW4)
        {
            if (temp + 10 <= 180) temp += 10;
        }
        else if (key == SW6)
        {
            break;
        }
    }
    return temp;
}
 
// Fixed 60-second pre-heat with fan ON 
static void pre_heat_screen(void)
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
 
    clcd_print("Pre-heating...  ", LINE1(0));
    clcd_print("Please wait 60s ", LINE2(0));
    clcd_print("Time:           ", LINE3(0));
    clcd_print("                ", LINE4(0));
 
    g_timer_seconds = 60;
    fan_on();
    timer_start();
 
    while (!timer_expired())
    {
        if (g_timer_tick)
        {
            g_timer_tick = 0;
            display_time(g_timer_seconds, LINE3(5));
        }
    }
 
    timer_stop();
    fan_off();
    g_timer_tick = 0;
}
 
void convection_mode(void)
{
    uint16_t seconds = 0;
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
    clcd_print("CONVECTION MODE ", LINE1(0));
    clcd_print("    (Bake)      ", LINE2(0));
    clcd_print("                ", LINE3(0));
    clcd_print("                ", LINE4(0));
    __delay_ms(1000);
 
    set_temperature_screen();
    pre_heat_screen();
    set_time_screen(&seconds);
 
    if (seconds == 0)
    {
        control_flag = MENU_SCREEN;
        return;
    }
 
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
    clcd_print("Convect Mode ", LINE1(0));
    display_time(seconds, LINE1(11));
 
    g_timer_seconds = seconds;
    run_operation_screen();
}
 
/* ================================================================== */
/*  SCREEN 6 - START / RE-HEAT (30 s fixed)                          */
/* ================================================================== */
void start_mode(void)
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_ms(2);
 
    clcd_print("Timer:    00:30 ", LINE1(0));
    clcd_print("SW4: +30        ", LINE2(0));
    clcd_print("SW5: Pause      ", LINE3(0));
    clcd_print("SW6: Stop       ", LINE4(0));
 
    g_timer_seconds = 30;
    run_operation_screen();
}