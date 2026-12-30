#include <limine.h>
#include <stdint.h>

#include "font8x8_basic.h"
#include "log.h"
#define SCALE 50

static struct limine_framebuffer *fb = 0;

static void putPixel(uint64_t x, uint64_t y, uint32_t rgb) {
    if (x >= fb->width || y >= fb->height)
        return;

    uint64_t bytes_pp = fb->bpp / 8;
    uint8_t *p = (uint8_t *)fb->address + y * fb->pitch + x * bytes_pp;

    switch (fb->bpp) {
    case 32: *(uint32_t *)p = rgb; break;
    case 24: p[0] = rgb; p[1] = rgb >> 8; p[2] = rgb >> 16; break;
    case 16: *(uint16_t *)p = (uint16_t)rgb; break;
    default: break;
    }
}

static void drawChar(char c, int scale, int x, int y, int colour) {
    char *character = font8x8_basic[(int)c];
    for (int row = 0; row < 8; row++) {
        char char_row_section = character[row];
        for (int column = 0; column < 8; column++) {

            if (char_row_section >> column & 0x1) {
                for (int x_scaler = 0; x_scaler < scale; x_scaler++) {
                    for (int y_scaler = 0; y_scaler < scale; y_scaler++) {
                        putPixel(x+column*scale+x_scaler, y+row*scale+y_scaler, colour);
                    }
                }
            }

        }
    }
}

void do_nothing(int time) {
    for (int i = 0; i < time; i++) {
        asm volatile("pause");
    }
}

void activate_console(struct limine_framebuffer *framebuffer) {
    fb = framebuffer;
    // + 1s are so that top and left sides get done as well, cannot set x and y to negative one because unsigned
    for (uint64_t y = fb->height + 1; y > 0; y--) {
        for (uint64_t x = fb->width + 1; x > 0; x--){
            putPixel(x-1, y-1, 0x000000);
        }
        do_nothing(5000);
    }
    int character = 33;
    while (1) {
        if (character % 126 == 0) 
            character = 32;

        for (int print = 1; print < 12; print++) {
            drawChar(character, print, 0+print*SCALE, 0+print*SCALE, 0xFFFFFF);
        }
        do_nothing(2000000);

        for (int print = 1; print < 12; print++) {
            drawChar(character, print, 0+print*SCALE, 0+print*SCALE, 0x000000);
        }
        character++;
    }
}
