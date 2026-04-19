#include "keyboard.h"
#include "ports.h"

static char keymap[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,
    'a','s','d','f','g','h','j','k','l',';','\'','`',0,'\\',
    'z','x','c','v','b','n','m',',','.','/',0,'*',0,' '
};

void keyboard_init() {}

char keyboard_getchar() {
    unsigned char scancode;

    while (1) {
        while (!(inb(0x64) & 1));
        scancode = inb(0x60);

        // Ignore key releases
        if (scancode & 0x80)
            continue;

        return keymap[scancode];
    }
}

