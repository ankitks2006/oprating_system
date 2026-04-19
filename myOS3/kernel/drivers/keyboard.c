#include "keyboard.h"

static unsigned char keyboard_map[128] = {
    0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' ', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '-',
    0, 0, 0, '+', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

static inline unsigned char inb(unsigned short port) {
    unsigned char result;
    asm volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

static inline void outb(unsigned short port, unsigned char data) {
    asm volatile("outb %0, %1" : : "a"(data), "Nd"(port));
}

void keyboard_init() {
    // Enable keyboard interrupts
    outb(0x21, 0xFD); // Enable IRQ1 (keyboard)
}

char keyboard_getchar() {
    unsigned char scancode;
    
    while (1) {
        // Wait for keyboard buffer to have data
        while ((inb(0x64) & 1) == 0);
        
        scancode = inb(0x60);
        
        // Check if key was pressed (not released)
        if (scancode & 0x80) {
            // Key release, ignore
            continue;
        }
        
        // Return mapped character
        return keyboard_map[scancode];
    }
}