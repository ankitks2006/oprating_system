// #define VIDEO_MEMORY 0xB8000
// #define WHITE_ON_BLUE 0x1F

// void clear_screen(){
//     char* video = (char*)VIDEO_MEMORY;
//     for (int i = 0; i < 80 * 25; i++) {
//         video[i * 2] = ' ';
//         video[i * 2 + 1] = WHITE_ON_BLUE;
//     }
// }

// void print(const char* str, int row, int col) {
//     char* video = (char*)VIDEO_MEMORY + (row * 160)+(col*2);
//     int i = 0;
//     while (str[i]) {
//         video[i * 2] = str[i];
//         video[i * 2 + 1] = WHITE_ON_BLUE;
//         i++;
//     }
// }

// // for taking input 
// static inline unsigned char inb(unsigned short port) {
//     unsigned char result;
//     asm volatile (
//         "inb %1, %0"
//         : "=a"(result)
//         : "Nd"(port)
//     );
//     return result;
// }
// void kernel_main() {
//     // clear screen
//     clear_screen();
//     print("===== SURAJ OS (32-bit) =====", 5 ,28);
//     print("Protected Mode Enabled", 7,22);
//     print("C Kernel Running Successfully", 9,22);
//     print("press A: About OS",11,28);
//     print("press c:clear Screen",13,22);
//     print("press R :for rebort")

//     while (1){
//         unsigned char sc = inb(0x60);
//         if(sc==0x1E){
//             print("This os is made by ankit kumar",14,18);
//         }
//         if (sc==0x2E){
//             clear_screen();
//             print("======= Ankit OS ======",4,28);
//         }
//         if(sc==0x13){
//             asm volatile("int $0x19");
//         }
//     }
// }

// code2

// #define VIDEO_MEMORY 0xB8000
// #define WHITE_ON_BLUE 0x1F
// #define WIDTH 80
// #define HEIGHT 25

// void clear_screen() {
//     char* video = (char*)VIDEO_MEMORY;
//     for (int i = 0; i < WIDTH * HEIGHT; i++) {
//         video[i * 2] = ' ';
//         video[i * 2 + 1] = WHITE_ON_BLUE;
//     }
// }

// void print(const char* str, int row, int col) {
//     char* video = (char*)VIDEO_MEMORY + (row * WIDTH * 2) + (col * 2);
//     for (int i = 0; str[i]; i++) {
//         video[i * 2] = str[i];
//         video[i * 2 + 1] = WHITE_ON_BLUE;
//     }
// }

// static inline unsigned char inb(unsigned short port) {
//     unsigned char result;
//     __asm__ __volatile__("inb %1, %0" : "=a"(result) : "Nd"(port));
//     return result;
// }

// char keymap[] = {
//     0, 27,'1','2','3','4','5','6','7','8','9','0','-','=', '\b',
//     '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
//     0,'a','s','d','f','g','h','j','k','l',';','\'','`',
//     0,'\\','z','x','c','v','b','n','m',',','.','/',0,
//     '*',0,' '
// };

// int strcmp(const char* a, const char* b) {
//     while (*a && (*a == *b)) {
//         a++; b++;
//     }
//     return *(unsigned char*)a - *(unsigned char*)b;
// }

// int starts_with(const char* str, const char* pre) {
//     while (*pre) {
//         if (*str++ != *pre++) return 0;
//     }
//     return 1;
// }

// #define CMD_MAX 128

// char cmd_buffer[CMD_MAX];
// int cmd_index = 0;

// int cursor_row = 2;
// int cursor_col = 2;

// void execute_command(const char* cmd) {

//     if (strcmp(cmd, "clear") == 0) {
//         clear_screen();
//         cursor_row = 0;
//         print("> ", cursor_row, 0);
//         cursor_row++;
//         cursor_col = 2;
//         return;
//     }

//     if (strcmp(cmd, "sysinfo") == 0) {
//         print("Suraj OS", cursor_row++, 0);
//         print("32-bit Protected Mode", cursor_row++, 0);
//         return;
//     }

//     if (starts_with(cmd, "mkdir ")) {
//         print("Directory created (not really)", cursor_row++, 0);
//         return;
//     }

//     print("Unknown command", cursor_row++, 0);
// }

// void shell_input() {

//     if (!(inb(0x64) & 1)) return;  // no key pressed

//     unsigned char sc = inb(0x60);

//     if (sc & 0x80) return; // key release

//     char c = keymap[sc];

//     if (c == '\n') {
//         cmd_buffer[cmd_index] = 0;
//         execute_command(cmd_buffer);
//         cmd_index = 0;
//         print("> ", cursor_row, 0);
//         cursor_col = 2;
//         return;
//     }

//     if (c == '\b' && cmd_index > 0) {
//         cmd_index--;
//         cursor_col--;
//         print(" ", cursor_row, cursor_col);
//         return;
//     }

//     if (c && cmd_index < CMD_MAX - 1) {
//         cmd_buffer[cmd_index++] = c;
//         char s[2] = {c, 0};
//         print(s, cursor_row, cursor_col++);
//     }
// }

// void kernel_main() {
//     clear_screen();
//     print("Suraj OS Shell", 0, 0);
//     print("> ", 2, 0);

//     while (1) {
//         shell_input();
        
//     }
// }


// #include "screen.h"
// #include "keyboard.h"
// #include "shell/shell.h"

// void kernel_main() {
//     clear_screen();
//     print("MyOS v0.1\n");
//     keyboard_init();
//     shell_start();
    

//     while (1);
// }

#include "screen.h"
#include "keyboard.h"
#include "shell/shell.h"
#include "fs/fs.h"

void init_fs_structure() {
    mkdir_recursive("/boot");
    mkdir_recursive("/dev");
    mkdir_recursive("/etc");
    mkdir_recursive("/home");
    mkdir_recursive("/lib");
    mkdir_recursive("/media");
    mkdir_recursive("/root");
    mkdir_recursive("/run");

    mkdir_recursive("/home/me");
    mkdir_recursive("/home/me/Desktop");
    mkdir_recursive("/home/me/Documents");
    mkdir_recursive("/home/me/Downloads");
    mkdir_recursive("/home/me/Pictures");
}

void kernel_main() {
    clear_screen();
    print("MyOS v0.1\n");

    keyboard_init();

    init_fs_structure(); // create initial folders

    shell_start(); // start shell

    while (1);
}





