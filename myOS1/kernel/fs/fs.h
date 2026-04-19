// #ifndef FS_H
// #define FS_H

// void mkdir(const char* name);

// #endif
#ifndef FS_H
#define FS_H

#include <stdint.h>

typedef struct {
    char name[32];
    uint8_t is_dir; // 1 = directory, 0 = file
} fs_entry;

// Basic functions
void mkdir(const char* path);
void mkdir_recursive(const char* path);
int fs_exists(const char* path);
int fs_list_dir(const char* path, fs_entry* entries, int max_entries);
void fs_create_file(const char* path);

#endif
