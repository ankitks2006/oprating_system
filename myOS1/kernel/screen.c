#include "screen.h"
#include <stdint.h>
static uint16_t* video = (uint16_t*)0xB8000;
static int cursor = 0;

void clear_screen() {
    for (int i = 0; i < 80 * 25; i++)
        video[i] = 0x0720;
    cursor = 0;
}


void print(const char* str) {
    while (*str) {
        if (*str == '\n') {
            cursor += 80 - (cursor % 80);
        } else {
            video[cursor++] = (0x07 << 8) | *str;
        }
        str++;
    }
}

