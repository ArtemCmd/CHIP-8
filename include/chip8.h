#ifndef _CHIP8_H_
#define _CHIP8_H_

#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint8_t memory[4096];
    uint8_t display[32][64];
    uint8_t V[15];
    uint16_t stack[15];
    uint8_t DT;
    uint8_t ST;
    uint8_t wait_key;
    uint8_t SP;
    uint16_t opcode;
    uint16_t PC;
    uint16_t I;
} chip8_state;

void chip8_init(chip8_state *state);
void chip8_load(chip8_state *state, FILE *rom);
void chip8_step(chip8_state *state);

#endif /* _CHIP8_H_ */
