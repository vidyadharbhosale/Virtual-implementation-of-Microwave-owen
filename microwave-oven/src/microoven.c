/*
 * File:   microoven.c
 * Author: Vidyadhar B
 */

#include <xc.h>
#include "microoven.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "main.h"

unsigned char sec, min, pre_heat_time;
extern unsigned char operational_flag;

void power_on_screen(void)
{
    /* Draw bar graph on top and bottom */
    for (unsigned int i = 0; i < 16; i++)
    {
        clcd_putch(BAR, LINE1(i));
        clcd_putch(BAR, LINE4(i));
    }

    clcd_print("Powering on",   LINE2(2));
    clcd_print("Microwave oven", LINE3(1));

    __delay_ms(5000);
}

void clear_screen(void)
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);
}

void menu_screen(void)
{
    clcd_print("1. Micro",     LINE1(0));
    clcd_print("2. Grill",     LINE2(0));
    clcd_print("3. Convection",LINE3(0));
    clcd_print("4. Start",     LINE4(0));
}

void set_time(unsigned char key, unsigned char reset_flag)
{
    static unsigned char blink_pos = 0; /* 0: seconds blinking, 1: minutes */
    static unsigned char key_count = 0;

    if (reset_flag == RESET_MODE)
    {
        blink_pos = 0;
        key_count = 0;
        key       = ALL_RELEASED;
        min       = 0;
        sec       = 0;
    }

    clcd_print("SET TIME MM:SS", LINE1(0));
    clcd_print("TIME -",         LINE2(0));
    clcd_print("*:CLEAR #:ENTER",LINE4(0));

    /* Handle numeric key entry */
    if (key != '*' && key != '#' && key != ALL_RELEASED)
    {
        key_count++;
        if (key_count <= 2)
        {
            sec = (sec * 10) + key;
            blink_pos = 0;
        }
        else
        {
            min = (min * 10) + key;
            blink_pos = 1;
        }
    }
    /* Clear key */
    else if (key == '*')
    {
        if (blink_pos == 0)
        {
            sec       = 0;
            key_count = 0;
        }
        else
        {
            min       = 0;
            key_count = 2;
        }
    }
    /* Enter key: start cooking */
    else if (key == '#')
    {
        FAN   = 1;
        TMR2ON = 1;

        operational_flag = DISPLAY_TIME;
        clear_screen();
    }

    /* Simple blink effect: overwrite current field with spaces */
    if (blink_pos == 0)
    {
        clcd_putch(' ', LINE2(9));
        clcd_putch(' ', LINE2(10));
    }
    else
    {
        clcd_putch(' ', LINE2(6));
        clcd_putch(' ', LINE2(7));
    }

    for (volatile unsigned char wait = 0; wait < 50; wait++);

    /* Re-draw time */
    clcd_putch((sec / 10) + '0', LINE2(9));
    clcd_putch((sec % 10) + '0', LINE2(10));
    clcd_print(":",               LINE2(8));
    clcd_putch((min / 10) + '0', LINE2(6));
    clcd_putch((min % 10) + '0', LINE2(7));
}

void time_display(void)
{
    clcd_print("Time:", LINE1(0));

    clcd_putch((min / 10) + '0', LINE1(9));
    clcd_putch((min % 10) + '0', LINE1(10));
    clcd_print(":",               LINE1(11));
    clcd_putch((sec / 10) + '0', LINE1(12));
    clcd_putch((sec % 10) + '0', LINE1(13));

    clcd_print("4.Start/Resume", LINE2(0));
    clcd_print("5.Pause",        LINE3(0));
    clcd_print("6.Stop",         LINE4(0));

    if (min == 0 && sec == 0)
    {
        clear_screen();
        TMR2ON = 0;
        FAN    = 0;

        clcd_print("Time up!",       LINE2(0));
        clcd_print("Enjoy the meal", LINE3(0));

        BUZZER = 1;
        __delay_ms(2000);
        BUZZER = 0;

        clear_screen();
        operational_flag = MENU_SCREEN;
    }
}

void set_temp(unsigned char key, unsigned char reset_flag)
{
    static unsigned char key_count = 0;
    static unsigned int  temp      = 0;

    if (reset_flag == RESET_MODE)
    {
        temp      = 0;
        key_count = 0;
        key       = ALL_RELEASED;
    }

    clcd_print("SET TEMP.",  LINE1(0));
    clcd_putch(DEGREE,       LINE1(11));
    clcd_print("C",          LINE1(12));
    clcd_print("TEMP -",     LINE2(0));
    clcd_print("*:CLEAR #:ENTER", LINE4(0));

    /* Display template before writing digits */
    clcd_putch(' ', LINE2(8));
    clcd_putch(' ', LINE2(9));
    clcd_putch(' ', LINE2(10));

    for (volatile unsigned char wait = 0; wait < 50; wait++);

    clcd_putch((temp / 100) + '0',        LINE2(8));
    clcd_putch(((temp / 10) % 10) + '0',  LINE2(9));
    clcd_putch((temp % 10) + '0',         LINE2(10));

    if (key != '*' && key != '#' && key != ALL_RELEASED)
    {
        if (key_count < 3)
        {
            temp = (temp * 10) + key;
            key_count++;
        }
    }
    else if (key == '*')
    {
        temp      = 0;
        key_count = 0;
    }
    else if (key == '#')
    {
        if (temp > 180)
        {
            temp = 180;
        }

        clear_screen();
        clcd_print("Pre-heating", LINE1(2));
        clcd_print("Time Rem :",  LINE3(0));
        clcd_print("sec",         LINE3(13));

        /* Simple 60 second pre-heat countdown driven by Timer2 ISR */
        pre_heat_time = 60;
        TMR2ON        = 1;

        while (pre_heat_time != 0)
        {
            clcd_putch((pre_heat_time / 100) + '0',        LINE3(10));
            clcd_putch(((pre_heat_time / 10) % 10) + '0',  LINE3(11));
            clcd_putch((pre_heat_time % 10) + '0',         LINE3(12));
        }

        TMR2ON = 0;
        clear_screen();

        /* After pre-heat, go to time setting (re-use MICRO_MODE time screen) */
        operational_flag = MICRO_MODE;
    }
}

void heat_food(void)
{
    /* Default quick start: 30 seconds */
    sec = 30;
    min = 0;

    FAN   = 1;
    TMR2ON = 1;

    operational_flag = DISPLAY_TIME;
}
