#ifndef MATRIX_KEYPAD_H
#define MATRIX_KEYPAD_H

#include <xc.h>
#include "main.h"

/* Initialise I/O for 4x3 or 4x4 matrix keypad (adjust wiring as needed) */
void init_matrix_keypad(void);

/* Read current key in "state" mode – returns:
 *  0-9, 1-12 for SW1-SW12, or ALL_RELEASED when no key is pressed.
 */
unsigned char read_matrix_keypad(unsigned char mode);

#endif /* MATRIX_KEYPAD_H */
