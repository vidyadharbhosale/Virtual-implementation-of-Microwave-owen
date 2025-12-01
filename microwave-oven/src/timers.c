/*
 * Timer2 configuration skeleton.
 * Configure Timer2 to generate 1 second tick (or suitable base)
 * and update sec, min, pre_heat_time in the ISR.
 */

#include "timers.h"
#include "microoven.h"
#include "main.h"

extern unsigned char sec, min, pre_heat_time;
extern unsigned char operational_flag;

void init_timer2(void)
{
    /* Example configuration assuming 20MHz Fosc – you will need to tune this
     * so that the Timer2 interrupt occurs every 1 second.
     */
    T2CON = 0x00;    /* Prescaler 1:1 (adjust as needed) */
    TMR2  = 0;
    PR2   = 250;     /* Dummy value – must be tuned */
    TMR2IF = 0;
    TMR2IE = 1;
}

/* Global interrupt routine – place in a single compilation unit in XC8 */
void __interrupt() isr(void)
{
    if (TMR2IF && TMR2IE)
    {
        TMR2IF = 0;

        /* This is a placeholder "software prescaler"
         * You should tune using a static counter so that we get ~1s tick.
         */
        static unsigned int soft_count = 0;
        if (++soft_count >= 4000) /* Magic number – adjust after measuring */
        {
            soft_count = 0;

            /* Countdown main cooking time */
            if (operational_flag == DISPLAY_TIME)
            {
                if (min > 0 || sec > 0)
                {
                    if (sec == 0)
                    {
                        if (min > 0)
                        {
                            min--;
                            sec = 59;
                        }
                    }
                    else
                    {
                        sec--;
                    }
                }
            }

            /* Countdown pre-heat time */
            if (pre_heat_time > 0)
            {
                pre_heat_time--;
            }
        }
    }
}
