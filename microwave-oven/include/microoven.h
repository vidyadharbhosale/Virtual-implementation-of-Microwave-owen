#ifndef MICROOVEN_H
#define MICROOVEN_H

#include <xc.h>
#include "main.h"

/* Custom characters */
#define BAR     0xFF
#define DEGREE  0xDF

void power_on_screen(void);
void menu_screen(void);
void set_time(unsigned char key, unsigned char reset_flag);
void time_display(void);
void set_temp(unsigned char key, unsigned char reset_flag);
void heat_food(void);

#endif /* MICROOVEN_H */
