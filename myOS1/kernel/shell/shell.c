

#include "shell.h"
#include "../screen.h"
#include "../keyboard.h"
#include "../string.h"
#include "../fs/fs.h"
#include <stdio.h>
#define MAX_INPUT 128
#define MAX_ENTRIES 64

static char input[MAX_INPUT];
static char current_dir[64] = "/";  // current directory

// Print shell prompt
// static void prompt() {
//     print("\nmyos> ");
// }

static void prompt() {
    print("\n");        // move to new line
    print(current_dir); // show current working directory
    print("/os> ");        // the prompt symbol
}
// Read a line from keyboard with backspace support
static void read_line() {
    int i = 0;
    char c;

    while (1) {
        c = keyboard_getchar();
        if (!c) continue;

        // Enter key
        if (c == '\n') {
            input[i] = 0;

            // Trim trailing spaces and newline
            int len = i;
            while (len > 0 && (input[len-1] == ' ' || input[len-1] == '\n' || input[len-1] == '\r')) {
                input[len-1] = 0;
                len--;
            }

            print("\n");
            return;
        }

        // Backspace key
        if (c == '\b') {
            if (i > 0) {
                i--;                 
                print("\b \b");      
            }
            continue;
        }

        // Normal character
        if (i < MAX_INPUT - 1) {
            input[i++] = c;
            print((char[]){c, 0});
        }
    }
}
// Helper to combine current_dir + name into full path
static void build_path(const char* name, char* out) {
    if (strcmp(current_dir, "/") == 0) {
        strcpy(out, "/");
        strcat(out, name);
    } else {
        strcpy(out, current_dir);
        strcat(out, "/");
        strcat(out, name);
    }
}

// cd command
static void cmd_cd(char* path) {
    if (strcmp(path, "..") == 0) {
        int len = strlen(current_dir);
        if (len == 1) return;  // already at root
        if (current_dir[len-1] == '/') len--;
        while (len > 0 && current_dir[len-1] != '/') len--;
        if (len == 0) len = 1;
        current_dir[len] = 0;
        return;
    }

    if (path[0] == '/') {
        strcpy(current_dir, path);
    } else {
        char temp[128];
        build_path(path, temp);
        strcpy(current_dir, temp);
    }
}
// LS command
static void cmd_ls() {
    fs_entry entries[MAX_ENTRIES];
    int count = fs_list_dir(current_dir, entries, MAX_ENTRIES);

    if (count == 0) {
        print("Directory is empty\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (entries[i].is_dir)
            print("[DIR] ");
        else
            print("[FILE] ");
        print(entries[i].name);
        print("\n");
    }
}

// MKDIR command
static void cmd_mkdir(char* name) {
    char path[128];
    if (strcmp(current_dir, "/") == 0) {
        strcpy(path, "/");
        strcat(path, name);
    } else {
        strcpy(path, current_dir);
        strcat(path, "/");
        strcat(path, name);
    }

    mkdir_recursive(path);
}

// TOUCH command
static void cmd_touch(char* name) {
    char path[128];
    if (strcmp(current_dir, "/") == 0) {
        strcpy(path, "/");
        strcat(path, name);
    } else {
        strcpy(path, current_dir);
        strcat(path, "/");
        strcat(path, name);
    }

    fs_create_file(path);
}

// Execute command
static void execute(char* cmd) {
    // Skip empty input
    if (strlen(cmd) == 0) return;

    // CLEAR
    if (strcmp(cmd, "clear") == 0) {
        clear_screen();
    }
    // LS
    else if (strcmp(cmd, "ls") == 0) {
        cmd_ls();
    }
    // MKDIR
    else if (strncmp(cmd, "mkdir", 5) == 0) {
        char* name = cmd + 5;
        while (*name == ' ') name++;

        if (*name == 0) {
            print("Usage: mkdir <name>\n");
            return;
        }

        cmd_mkdir(name);
    }
    // TOUCH
    else if (strncmp(cmd, "touch", 5) == 0) {
        char* name = cmd + 5;
        while (*name == ' ') name++;

        if (*name == 0) {
            print("Usage: touch <name>\n");
            return;
        }

        cmd_touch(name);
    }
    else if (strncmp(cmd, "cd", 2) == 0) {
    char* path = cmd + 2;
    while (*path == ' ') path++;
    if (*path == 0) {
        print("Usage: cd <directory>\n");
        return;
    }
    cmd_cd(path);
    }
    else {
        print("Unknown command\n");
    }

}

// Main shell loop
void shell_start() {
    while (1) {
        prompt();
        read_line();
        execute(input);
    }
}
