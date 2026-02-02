#ifndef _GRAPHICS_H_
#define _GRAPHICS_H_

#include <chip8.h>
#include <stdint.h>

void graphics_init(void);
void graphics_render(chip8_state *state, uint8_t sx, uint8_t sy, uint8_t width, uint8_t height);
void graphics_close(void);

#endif /* _GRAPHICS_H_ */
