#ifndef CLCD_H
#define CLCD_H

#include <xc.h>

/* Instruction/Data select */
#define INST_MODE   0
#define DATA_MODE   1

/* Commands */
#define CLEAR_DISP_SCREEN 0x01

/* Position helpers for a 16x4 CLCD mapped linearly */
#define LINE1(x)   (0x80 + (x))
#define LINE2(x)   (0xC0 + (x))
#define LINE3(x)   (0x90 + (x))
#define LINE4(x)   (0xD0 + (x))

void init_clcd(void);
void clcd_write(unsigned char byte, unsigned char mode);
void clcd_print(const char *data, unsigned char addr);
void clcd_putch(const char data, unsigned char addr);

#endif /* CLCD_H */
