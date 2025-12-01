/*
 * Matrix keypad driver skeleton – adjust port and mapping to match your hardware/emulator.
 */

#include "matrix_keypad.h"

void init_matrix_keypad(void)
{
    /* Example: Rows -> RD0-RD3, Cols -> RD4-RD7 */
    /* Configure directions here */
}

unsigned char read_matrix_keypad(unsigned char mode)
{
    (void)mode;
    /* TODO: Implement row/column scanning and map to key numbers.
     * For now, this is a stub that always returns ALL_RELEASED.
     */
    return ALL_RELEASED;
}
