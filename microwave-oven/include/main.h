#ifndef MAIN_H
#define MAIN_H

#include <xc.h>

/* --------- CLOCK CONFIG (adjust as per your setup) ---------- */
#define _XTAL_FREQ 20000000UL

/* --------- STATE MACHINE FLAGS ---------- */
#define POWER_ON_SCREEN   0
#define MENU_SCREEN       1
#define MICRO_MODE        2
#define DISPLAY_TIME      3
#define PAUSE             4
#define STOP              5
#define GRILL_MODE        6
#define CONVECTION_MODE   7
#define START_MODE        8

/* --------- RESET FLAGS ---------- */
#define RESET_NOTHING     0
#define RESET_MODE        1

/* --------- KEYPAD SPECIAL VALUES ---------- */
#define ALL_RELEASED      0xFF
#define STATE             0   /* state mode read for keypad */

/* --------- HARDWARE MAPPINGS (ADJUST TO YOUR BOARD) ---------- */
/* Example: FAN on RC2, BUZZER on RC1, etc. */
#define FAN_MODE   TRISC2
#define FAN        RC2

#define BUZZER_MODE TRISC1
#define BUZZER      RC1

/* Timer2 control bit from XC8 headers */
#define TMR2ON     T2CONbits.TMR2ON

void init_config(void);
void clear_screen(void);

#endif /* MAIN_H */
