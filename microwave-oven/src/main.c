/*
 * File:   main.c
 * Project: Microwave Oven Simulation on PIC16F877A (PICSimLab)
 * Author: Vidyadhar B
 */

#include <xc.h>
#include "clcd.h"
#include "main.h"
#include "microoven.h"
#include "matrix_keypad.h"
#include "timers.h"

#pragma config WDTE = OFF  // Watchdog Timer Disable

unsigned char operational_flag = POWER_ON_SCREEN;
unsigned char reset_flag       = RESET_NOTHING;

extern unsigned char sec, min;

void init_config(void)
{
    /* Initialize CLCD */
    init_clcd();

    /* Initialize keypad */
    init_matrix_keypad();

    /* Configure fan output */
    FAN_MODE = 0;
    FAN      = 0;

    /* Configure buzzer output */
    BUZZER_MODE = 0;
    BUZZER      = 0;

    /* Configure Timer2 + interrupts */
    init_timer2();
    PEIE = 1;
    GIE  = 1;
}

void main(void)
{
    init_config();

    unsigned char key;
    unsigned char start_mode = 0;  /* Flag used only in START_MODE to add +30s */

    while (1)
    {
        /* Read key in "state" mode (returns key code or ALL_RELEASED) */
        key = read_matrix_keypad(STATE);

        /* --------- TOP-LEVEL MENU HANDLING ---------- */
        if (operational_flag == MENU_SCREEN)
        {
            if (key == 1)
            {
                clear_screen();
                start_mode       = 0;
                operational_flag = MICRO_MODE;

                clcd_print("Power = 900W", LINE2(0));
                __delay_ms(2000);
                clear_screen();

                reset_flag = RESET_MODE;
            }
            else if (key == 2)
            {
                operational_flag = GRILL_MODE;
                start_mode       = 0;
                clear_screen();
                reset_flag = RESET_MODE;
            }
            else if (key == 3)
            {
                operational_flag = CONVECTION_MODE;
                start_mode       = 0;
                clear_screen();
                reset_flag = RESET_MODE;
            }
            else if (key == 4)
            {
                clear_screen();
                operational_flag = START_MODE;
                start_mode       = 1;
                reset_flag       = RESET_MODE;
            }
        }

        /* --------- RUNTIME CONTROL KEYS (TIME SCREEN) ---------- */
        if (operational_flag == DISPLAY_TIME)
        {
            /* 4 -> Start/Resume (or +30 sec in START_MODE) */
            if (key == 4)
            {
                if (start_mode)
                {
                    /* Add 30 seconds (for quick start mode) */
                    sec = sec + 30;
                    if (sec > 59)
                    {
                        min++;
                        sec -= 60;
                    }
                }
            }
            /* 5 -> Pause */
            else if (key == 5)
            {
                operational_flag = PAUSE;
            }
            /* 6 -> Stop */
            else if (key == 6)
            {
                operational_flag = STOP;
            }
        }
        else if (operational_flag == PAUSE)
        {
            if (key == 4)
            {
                /* Resume */
                FAN   = 1;
                TMR2ON = 1;
                operational_flag = DISPLAY_TIME;
            }
        }

        /* --------- STATE MACHINE ---------- */
        switch (operational_flag)
        {
            case POWER_ON_SCREEN:
                power_on_screen();
                operational_flag = MENU_SCREEN;
                clear_screen();
                break;

            case MENU_SCREEN:
                menu_screen();
                break;

            case MICRO_MODE:
                set_time(key, reset_flag);
                break;

            case DISPLAY_TIME:
                time_display();
                break;

            case PAUSE:
                FAN   = 0;
                TMR2ON = 0;
                break;

            case STOP:
                FAN   = 0;
                TMR2ON = 0;
                clear_screen();
                operational_flag = MENU_SCREEN;
                break;

            case GRILL_MODE:
                set_time(key, reset_flag);
                break;

            case CONVECTION_MODE:
                set_temp(key, reset_flag);
                break;      /* IMPORTANT: prevent fall-through to START_MODE */

            case START_MODE:
                heat_food();
                break;
        }

        /* Reset flag is consumed each loop */
        reset_flag = RESET_NOTHING;
    }
}
