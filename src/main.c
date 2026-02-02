#include <stdio.h>
#include <graphics.h>
#include <keyboard.h>
#include <sound.h>
#include <chip8.h>

static chip8_state state;

int main(int argc, char* argv[]) {
    FILE *rom;

    if (argc == 1) {
        puts("Usage: chip8.exe [filename].\n    filename is the CHIP-8 ROM file.");
        return 0;
    }

    rom = fopen(argv[1], "rb");

    if (rom == NULL) {
        puts("File not found.\n");
        return 1;
    }

    chip8_init(&state);
    chip8_load(&state, rom);
    fclose(rom);

    graphics_init();
    keyboard_init();

    for (;;) {
        if (keyboard_get_key() == KEY_ESC) {
            break;
        }

        chip8_step(&state);
    }

    keyboard_close();
    graphics_close();
    sound_stop();

    return 0;
}
