#include <graphics.h>
#include <stdint.h>
#include <i86.h>
#include <chip8.h>

static uint8_t prev_mode;
static uint8_t prev_page;

void graphics_init() {
    union REGS regs;

    /* Get Video State */
    regs.h.ah = 0x0F;
    int86(0x10, &regs, &regs);

    /* AH - number of screen columns */
    prev_mode = regs.h.al;
    prev_page = regs.h.bh;

    /* Set video mode */
    regs.h.ah = 0x00;
    regs.h.al = 0x06; /* 640x200x1 */

    int86(0x10, &regs, &regs);
}

void graphics_render(chip8_state *state, uint8_t sx, uint8_t sy, uint8_t width, uint8_t height) {
    uint8_t x;
    uint8_t y;
    uint8_t py;
    uint8_t i;
    uint8_t pixel;
    unsigned short __far *offset;

    for (y = sy; y < (sy + height); y++) {
        for (x = sx >> 3; x < ((sx + width) >> 3); x++) {
            pixel = 0;

            for (i = 0; i < 8; i++) {
                pixel |= state->display[y][(x << 3) + i] << (7 - i);
            }

            py = 84 + y;
            offset = (unsigned short __far *)MK_FP(0xB800, ((py >> 1) * 80 + (195 + x)) | ((py & 1) << 13));
            *offset = pixel;
        }
    }
}

void graphics_close(void) {
    union REGS regs;

    /* Set video mode */
    regs.h.ah = 0x00;
    regs.h.al = prev_mode;

    int86(0x10, &regs, &regs);

    /* Set Video page */
    regs.h.ah = 0x05;
    regs.h.al = prev_page;

    int86(0x10, &regs, &regs);
}
