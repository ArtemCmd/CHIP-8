#include <keyboard.h>
#include <conio.h>
#include <dos.h>
#include <stdint.h>
#include <ports.h>

static char current_key;
static void interrupt (*old_keyb_int)(void);

static void interrupt keyb_int(void) {
    uint8_t temp;

    _asm {
        cli /* Disable interrupts */
    };

    temp = inp(PPI_PORT_A); /* Get data */

    if (temp & 0x80) { /* Released */
        current_key = -1;
    } else {           /* Pressed */
        current_key = temp & 0x7f;
    }

    temp = inp(PPI_PORT_B);

    outp(PPI_PORT_B, temp | 0x80); /* Set keyboard clear bit */
    outp(PPI_PORT_B, temp & 0x7F); /* Unset keyboard clear bit */
    outp(PIC_COMMAND_PORT, 0x20);  /* Send a EOI (End Of Interrupt) command to the PIC */

    _asm {
        sti /* Enable interrupts */
    };
}

void keyboard_init(void) {
    old_keyb_int = _dos_getvect(0x09);
    _dos_setvect(0x09, keyb_int);
}

void keyboard_close(void) {
    _dos_setvect(0x09, old_keyb_int);
}

char keyboard_get_key(void) {
    return current_key;
}
