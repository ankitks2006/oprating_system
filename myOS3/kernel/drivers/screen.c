#include "screen.h"

static volatile uint16_t* video_memory = (volatile uint16_t*)0xB8000;
static int cursor_x = 0;
static int cursor_y = 0;

void screen_init() {
    // Clear screen
    for (int i = 0; i < 80 * 25; i++) {
        video_memory[i] = (0x07 << 8) | ' ';
    }
    cursor_x = 0;
    cursor_y = 0;
}
// Clear entire screen
void screen_clear() {
    for (int i = 0; i < 80 * 25; i++) {
        video_memory[i] = (0x07 << 8) | ' ';
    }
    cursor_x = 0;
    cursor_y = 0;
}

void print(const char* str) {
    while (*str) {
        if (*str == '\n') {
            cursor_x = 0;
            cursor_y++;
        } else {
            int pos = cursor_y * 80 + cursor_x;
            video_memory[pos] = (0x07 << 8) | *str;
            cursor_x++;
            if (cursor_x >= 80) {
                cursor_x = 0;
                cursor_y++;
            }
        }
        
        // Scroll if needed
        if (cursor_y >= 25) {
            // Move all lines up
            for (int i = 0; i < 24 * 80; i++) {
                video_memory[i] = video_memory[i + 80];
            }
            // Clear last line
            for (int i = 24 * 80; i < 25 * 80; i++) {
                video_memory[i] = (0x07 << 8) | ' ';
            }
            cursor_y = 24;
        }
        
        str++;
    }
}

// Graphics functions (will work when in graphics mode)
void put_pixel(uint32_t x, uint32_t y, uint32_t color) {
    // This will only work in graphics mode
    // For now, do nothing in text mode
}

void draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t color) {
    // Graphics mode only
}

void draw_char(uint32_t x, uint32_t y, char c, uint32_t fg, uint32_t bg) {
    // Graphics mode only
}

void draw_string(uint32_t x, uint32_t y, const char* str, uint32_t fg, uint32_t bg) {
    // Graphics mode only
}