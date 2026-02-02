#include <chip8.h>
#include <keyboard.h>
#include <graphics.h>
#include <sound.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#define OPCODE_N   (uint8_t)(state->opcode & 0x000F)
#define OPCODE_KK  (uint8_t)(state->opcode & 0x00FF)
#define OPCODE_NNN state->opcode & 0x0FFF
#define OPCODE_X   (uint8_t)((state->opcode & 0x0F00) >> 8)
#define OPCODE_Y   (uint8_t)((state->opcode & 0x00F0) >> 4)

#define MEMORY_MASK 0x0FFF
#define ADVANCE_PC  state->PC = (state->PC + 2) & MEMORY_MASK

const static uint8_t font[] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0,
    0x20, 0x60, 0x20, 0x20, 0x70,
    0xF0, 0x10, 0xF0, 0x80, 0xF0,
    0xF0, 0x10, 0xF0, 0x10, 0xF0,
    0x90, 0x90, 0xF0, 0x10, 0x10,
    0xF0, 0x80, 0xF0, 0x10, 0xF0,
    0xF0, 0x80, 0xF0, 0x90, 0xF0,
    0xF0, 0x10, 0x20, 0x40, 0x40,
    0xF0, 0x90, 0xF0, 0x90, 0xF0,
    0xF0, 0x90, 0xF0, 0x10, 0xF0,
    0xF0, 0x90, 0xF0, 0x90, 0x90,
    0xE0, 0x90, 0xE0, 0x90, 0xE0,
    0xF0, 0x80, 0x80, 0x80, 0xF0,
    0xE0, 0x90, 0x90, 0x90, 0xE0,
    0xF0, 0x80, 0xF0, 0x80, 0xF0,
    0xF0, 0x80, 0xF0, 0x80, 0x80
};

const static uint8_t keys[] = {
    KEY_X, KEY_1, KEY_2, KEY_3,
    KEY_Q, KEY_W, KEY_E, KEY_A,
    KEY_S, KEY_D, KEY_Z, KEY_C,
    KEY_4, KEY_R, KEY_F, KEY_V
};

/* Opcodes */

static void opcode_0(chip8_state *state) {
    switch(OPCODE_KK) {
        case 0xE0: /* CLS */
            memset(state->display, 0, sizeof(state->display));
            graphics_render(state, 0, 0, 64, 32);
            break;
        case 0xEE: /* RET */
            if (state->SP > 0) {
                state->PC = state->stack[--state->SP];
            }
            break;
        default:
            break;
    }
}

static void opcode_1(chip8_state *state) { /* JP addr */
    state->PC = OPCODE_NNN;
}

static void opcode_2(chip8_state *state) { /* CALL addr */
    if (state->SP < 16) {
        state->stack[state->SP++] = state->PC;
        state->PC = OPCODE_NNN;
    }
}

static void opcode_3(chip8_state *state) { /* SE Vx, byte */
    if (state->V[OPCODE_X] == OPCODE_KK) {
        ADVANCE_PC;
    }
}

static void opcode_4(chip8_state *state) { /* SNE Vx, byte */
    if (state->V[OPCODE_X] != OPCODE_KK) {
        ADVANCE_PC;
    }
}

static void opcode_5(chip8_state *state) { /* SE Vx, Vy */
    if (state->V[OPCODE_X] == state->V[OPCODE_Y]) {
        ADVANCE_PC;
    }
}

static void opcode_6(chip8_state *state) { /* LD Vx, byte */
    state->V[OPCODE_X] = OPCODE_KK;
}

static void opcode_7(chip8_state *state) { /* ADD Vx, byte */
    state->V[OPCODE_X] += OPCODE_KK;
}

static void opcode_8(chip8_state *state) {
    uint8_t x = OPCODE_X;
    uint8_t y = OPCODE_Y;
    uint16_t val;

    switch(OPCODE_N) {
        case 0x00: /* LD Vx, Vy */
            state->V[x] = state->V[y];
            break;
        case 0x01: /* OR Vx, Vy */
            state->V[x] |= state->V[y];
            break;
        case 0x02: /* AND Vx, Vy */
            state->V[x] &= state->V[y];
            break;
        case 0x03: /* XOR Vx, Vy */
            state->V[x] ^= state->V[y];
            break;
        case 0x04: /* ADD Vx, Vy */
            val = state->V[x] + state->V[y];
            state->V[x] = (uint8_t)val;
            state->V[0x0F] = val > 0xFF;
            break;
        case 0x05: /* SUB Vx, Vy */
            state->V[0x0F] = state->V[x] > state->V[y];
            state->V[x] = state->V[x] - state->V[y];
            break;
        case 0x06: /* SHR Vx {, Vy} */
            state->V[0x0F] = state->V[x] & 0x01;
            state->V[x] >>= 1;
            break;
        case 0x07: /* SUBN Vx, Vy */
            state->V[0x0F] = state->V[x] > state->V[y];
            state->V[x] = state->V[y] - state->V[x];
            break;
        case 0x0E: /* SHL Vx {, Vy} */
            state->V[0x0F] = state->V[x] >> 7;
            state->V[x] <<= 1;
            break;
        default:
            break;
    }
}

static void opcode_9(chip8_state *state) { /* SNE Vx, Vy */
    if (state->V[OPCODE_X] != state->V[OPCODE_Y]) {
        ADVANCE_PC;
    }
}

static void opcode_A(chip8_state *state) { /* LD I, addr */
    state->I = OPCODE_NNN;
}

static void opcode_B(chip8_state *state) { /* JP V0, addr */
    state->PC = (state->V[0] + OPCODE_NNN) & MEMORY_MASK;
}

static void opcode_C(chip8_state *state) { /* RND Vx, byte */
    state->V[OPCODE_X] = ((uint8_t)rand() % 256) & OPCODE_KK;
}

static void opcode_D(chip8_state *state) { /* DRW Vx, Vy, nibble */
    uint8_t x_pos = state->V[OPCODE_X];
    uint8_t y_pos = state->V[OPCODE_Y];
    uint8_t sprite_row;
    uint8_t *display_row;
    uint8_t *display_col;
    uint8_t i;
    uint8_t j;

    state->V[0x0F] = 0;

    for(i = 0; i < OPCODE_N; i++) {
        sprite_row = state->memory[(state->I + i) & MEMORY_MASK];
        display_row = &state->display[(y_pos + i) & 31];

        for(j = 0; j < 8; j++) {
            display_col = &display_row[(x_pos + j) & 63];
            state->V[0x0F] |= *display_col;
            *display_col ^= (sprite_row >> (7 - j)) & 0x01;
        }
    }

    graphics_render(state, x_pos & 63, y_pos & 31, 64 - x_pos, i);
}

static void opcode_E(chip8_state *state) {
    char key;

    switch(OPCODE_KK) {
        case 0x9E: /* SKP Vx */
            key = keys[state->V[OPCODE_X] & 0x0F];

            if (key == keyboard_get_key()) {
                ADVANCE_PC;
            }
            break;
        case 0xA1: /* SKNP Vx */
            key = keys[state->V[OPCODE_X] & 0x0F];

            if (key != keyboard_get_key()) {
                ADVANCE_PC;
            }
            break;
        default:
            break;
    }
}

static void opcode_F(chip8_state *state) {
    uint8_t x = OPCODE_X;
    uint8_t i;

    switch(OPCODE_KK) {
        case 0x07: /* LD Vx, DT */
            state->V[x] = state->DT;
            break;
        case 0x0A: /* LD Vx, K */
            state->wait_key = x;
            break;
        case 0x15: /* LD DT, Vx */
            state->DT = state->V[x];
            break;
        case 0x18: /* LD ST, Vx */
            state->ST = state->V[x];

            if (state->ST > 1) {
                sound_start();
            }
            break;
        case 0x1E: /* ADD I, Vx */
            state->I += state->V[x];
            break;
        case 0x29: /* LD F, Vx */
            state->I = 5 * (state->V[x] & 0x0F);
            break;
        case 0x33: /* LD B, Vx */
            state->memory[state->I & MEMORY_MASK] = state->V[x] / 100;
            state->memory[(state->I + 1) & MEMORY_MASK] = (state->V[x] / 10) % 10;
            state->memory[(state->I + 2) & MEMORY_MASK] = state->V[x] & 10;
            break;
        case 0x55: /* LD [I], Vx */
            for(i = 0; i <= x; i++) {
                state->memory[(state->I + i) & MEMORY_MASK] = state->V[i];
            }
            break;
        case 0x65: /* LD Vx, [I] */
            for(i = 0; i <= x; i++) {
                state->V[i] = state->memory[(state->I + i) & MEMORY_MASK];
            }
            break;
        default:
            break;
    }
}

static void (*opcodes[16])(chip8_state *state) = {
    opcode_0, opcode_1, opcode_2, opcode_3, opcode_4, opcode_5,
    opcode_6, opcode_7, opcode_8, opcode_9, opcode_A, opcode_B, 
    opcode_C, opcode_D, opcode_E, opcode_F
};

void chip8_init(chip8_state *state) {
    memset(state, 0, sizeof(chip8_state));
    memcpy(state->memory, font, sizeof(font));
}

void chip8_load(chip8_state *state, FILE *rom) {
    uint16_t rom_sz;

    fseek(rom, 0L, SEEK_END);
    rom_sz = ftell(rom);
    fseek(rom, 0L, SEEK_SET);

    fread(&state->memory[0x0200], sizeof(uint8_t), rom_sz, rom);
    state->PC = 0x0200;
}

void chip8_step(chip8_state *state) {
    uint8_t current_key;
    uint8_t i;

    if (state->wait_key) {
        current_key = keyboard_get_key();

        for (i = 0; i < sizeof(keys); i++) {
            if (current_key == keys[i]) {
                state->V[state->wait_key] = i;
                state->wait_key = 0;
                break;
            }
        }

        if (state->wait_key) {
            return;
        }
    }

    if (state->DT > 0) {
        state->DT--;
    }

    if (state->ST > 1) {
        state->ST--;

        if (state->ST == 0) {
            sound_stop();
        }
    }

    state->opcode = (state->memory[state->PC] << 8) | state->memory[(state->PC + 1) & MEMORY_MASK];
    ADVANCE_PC;
    opcodes[state->opcode >> 12](state);
}
