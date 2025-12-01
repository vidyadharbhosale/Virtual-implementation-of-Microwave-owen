/*
 * Very simple CLCD driver skeleton – adjust pin mapping for your hardware.
 */

#include "clcd.h"

static void clcd_busy_wait(void)
{
    /* For simplicity, fixed delay – can be improved with busy flag */
    __delay_ms(2);
}

void init_clcd(void)
{
    /* Configure CLCD pins here (RS, RW, EN, D4-D7 as outputs) */
    /* This is board-specific and left as an exercise / TODO */

    __delay_ms(20);
    /* Init sequence for 4-bit mode can go here */
}

void clcd_write(unsigned char byte, unsigned char mode)
{
    /* mode = INST_MODE or DATA_MODE */
    /* TODO: Implement 4-bit write based on your pin connections */
    (void)byte;
    (void)mode;
    clcd_busy_wait();
}

void clcd_print(const char *data, unsigned char addr)
{
    /* Set DDRAM address first */
    clcd_write(addr, INST_MODE);
    while (*data)
    {
        clcd_write(*data++, DATA_MODE);
    }
}

void clcd_putch(const char data, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    clcd_write(data, DATA_MODE);
}
