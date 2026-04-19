// #include "fs.h"
// #include "../screen.h"

// void mkdir(const char* name) {
//     print("\n[fs] directory created: ");
//     print(name);
// }

#include "fs.h"
#include "../screen.h"
#include <string.h>

#define MAX_FILES 128

typedef struct {
    char name[32];
    uint8_t is_dir;
    char parent[64]; // store full path of parent
} fs_node;

fs_node fs_nodes[MAX_FILES];
int fs_count = 0;

// Helper: check if path exists
int fs_exists(const char* path) {
    for (int i = 0; i < fs_count; i++) {
        if (strcmp(fs_nodes[i].name, path) == 0) return 1;
    }
    return 0;
}

// Basic mkdir (single folder)
void mkdir(const char* path) {
    if (!fs_exists(path) && fs_count < MAX_FILES) {
        strcpy(fs_nodes[fs_count].name, path);
        fs_nodes[fs_count].is_dir = 1;
        fs_count++;
        print("\n[fs] directory created: ");
        print(path);
    }
}

// Recursive mkdir
void mkdir_recursive(const char* path) {
    char temp[256] = {0};
    int i = 0;
    for (i = 0; path[i] != '\0'; i++) {
        temp[i] = path[i];
        if (path[i] == '/' || path[i+1] == '\0') {
            temp[i+1] = '\0';
            if (strlen(temp) > 1 && !fs_exists(temp)) {
                mkdir(temp);
            }
        }
    }
}

// Fake list_dir (lists children of a path)
int fs_list_dir(const char* path, fs_entry* entries, int max_entries) {
    int count = 0;
    for (int i = 0; i < fs_count && count < max_entries; i++) {
        // List only nodes starting with path
        if (strncmp(fs_nodes[i].name, path, strlen(path)) == 0) {
            // Skip the folder itself
            if (strcmp(fs_nodes[i].name, path) == 0) continue;

            strcpy(entries[count].name, fs_nodes[i].name + strlen(path));
            entries[count].is_dir = fs_nodes[i].is_dir;
            count++;
        }
    }
    return count;
}

// Create a file
void fs_create_file(const char* path) {
    if (!fs_exists(path) && fs_count < MAX_FILES) {
        strcpy(fs_nodes[fs_count].name, path);
        fs_nodes[fs_count].is_dir = 0;
        fs_count++;
        print("\n[fs] file created: ");
        print(path);
    }
}

