#include <sound.h>
#include <conio.h>
#include <stdint.h>
#include <ports.h>

#define SOUND_FREQ         500

#define PIT_FREQ           1193180
#define PIT_CHANNEL_COUNT  PIT_FREQ / SOUND_FREQ

void sound_start(void) {
    uint8_t tmp;
    
    outp(PIT_PORT_CONTROL, 0xB6);
    outp(PIT_PORT_CHANNEL_2, (uint8_t)PIT_CHANNEL_COUNT);
    outp(PIT_PORT_CHANNEL_2, (uint8_t)(PIT_CHANNEL_COUNT >> 8));

    tmp = inp(PPI_PORT_B);

  	if (tmp != (tmp | 0x03)) {
 		outp(PPI_PORT_B, tmp | 0x03);
 	}
}

void sound_stop(void) {
    uint8_t tmp = inp(PPI_PORT_B) & 0xFC;
 	outp(PPI_PORT_B, tmp);
}
