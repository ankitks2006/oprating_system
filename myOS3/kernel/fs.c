// // kernel/fs.c - Simple File System
// #include "fs.h"
// #include "drivers/screen.h"
// #include "string.h"  // Add this line

// #define MAX_FILES 100
// #define MAX_FILENAME 32

// struct file {
//     char name[MAX_FILENAME];
//     char* data;
//     int size;
//     int is_dir; // 1 = directory, 0 = file
// };

// // Define the variables (they're declared extern in fs.h)
// struct file files[MAX_FILES];
// int file_count = 0;
// char current_dir[64] = "/";

// void fs_init() {
//     // Create root directory
//     strcpy(files[0].name, "/");
//     files[0].is_dir = 1;
//     files[0].data = 0;
//     files[0].size = 0;
//     file_count = 1;
    
//     // Create some default directories
//     strcpy(files[1].name, "home");
//     files[1].is_dir = 1;
//     files[1].data = 0;
//     files[1].size = 0;
//     file_count++;
    
//     strcpy(files[2].name, "documents");
//     files[2].is_dir = 1;
//     files[2].data = 0;
//     files[2].size = 0;
//     file_count++;
    
//     strcpy(files[3].name, "downloads");
//     files[3].is_dir = 1;
//     files[3].data = 0;
//     files[3].size = 0;
//     file_count++;
// }

// void create_file(char* name, char* content) {
//     if (file_count >= MAX_FILES) {
//         print("Error: Maximum files reached\n");
//         return;
//     }
    
//     struct file* f = &files[file_count];
//     strcpy(f->name, name);
//     f->is_dir = 0;
//     f->size = strlen(content);
//     f->data = content;
    
//     print("Created file: ");
//     print(name);
//     print("\n");
    
//     file_count++;
// }

// void create_directory(char* name) {
//     if (file_count >= MAX_FILES) {
//         print("Error: Maximum files reached\n");
//         return;
//     }
    
//     struct file* f = &files[file_count];
//     strcpy(f->name, name);
//     f->is_dir = 1;
//     f->data = 0;
//     f->size = 0;
    
//     print("Created directory: ");
//     print(name);
//     print("\n");
    
//     file_count++;
// }

// void list_files() {
//     print("Files in ");
//     print(current_dir);
//     print(":\n");
    
//     int count = 0;
//     for (int i = 0; i < file_count; i++) {
//         // Only show files in current directory (simplified)
//         print("  ");
//         if (files[i].is_dir) {
//             print("[DIR]  ");
//         } else {
//             print("[FILE] ");
//         }
//         print(files[i].name);
//         if (!files[i].is_dir) {
//             print(" (");
//             // Show size
//             char size_str[16];
//             int size = files[i].size;
//             int j = 0;
//             if (size == 0) {
//                 print("0");
//             } else {
//                 while (size > 0) {
//                     size_str[j++] = '0' + (size % 10);
//                     size /= 10;
//                 }
//                 while (j > 0) {
//                     print((char[]){size_str[--j], 0});
//                 }
//             }
//             print(" bytes)");
//         }
//         print("\n");
//         count++;
//     }
    
//     if (count == 0) {
//         print("  (empty)\n");
//     }
// }

// kernel/fs.c - Simple File System
#include "fs.h"
#include "drivers/screen.h"

// Declare string functions from kernel.c
extern int strlen(const char* str);
extern void strcpy(char* dest, const char* src);

#define MAX_FILES 100
#define MAX_FILENAME 32

struct file {
    char name[MAX_FILENAME];
    char* data;
    int size;
    int is_dir; // 1 = directory, 0 = file
};

// Define the variables (they're declared extern in fs.h)
struct file files[MAX_FILES];
int file_count = 0;
char current_dir[64] = "/";

void fs_init() {
    // Create root directory
    strcpy(files[0].name, "/");
    files[0].is_dir = 1;
    files[0].data = 0;
    files[0].size = 0;
    file_count = 1;
    
    // Create some default directories
    strcpy(files[1].name, "home");
    files[1].is_dir = 1;
    files[1].data = 0;
    files[1].size = 0;
    file_count++;
    
    strcpy(files[2].name, "documents");
    files[2].is_dir = 1;
    files[2].data = 0;
    files[2].size = 0;
    file_count++;
    
    strcpy(files[3].name, "downloads");
    files[3].is_dir = 1;
    files[3].data = 0;
    files[3].size = 0;
    file_count++;
}

void create_file(char* name, char* content) {
    if (file_count >= MAX_FILES) {
        print("Error: Maximum files reached\n");
        return;
    }
    
    struct file* f = &files[file_count];
    strcpy(f->name, name);
    f->is_dir = 0;
    f->size = strlen(content);
    f->data = content;
    
    print("Created file: ");
    print(name);
    print("\n");
    
    file_count++;
}

void create_directory(char* name) {
    if (file_count >= MAX_FILES) {
        print("Error: Maximum files reached\n");
        return;
    }
    
    struct file* f = &files[file_count];
    strcpy(f->name, name);
    f->is_dir = 1;
    f->data = 0;
    f->size = 0;
    
    print("Created directory: ");
    print(name);
    print("\n");
    
    file_count++;
}

void list_files() {
    print("Files in ");
    print(current_dir);
    print(":\n");
    
    int count = 0;
    for (int i = 0; i < file_count; i++) {
        // Only show files in current directory (simplified)
        print("  ");
        if (files[i].is_dir) {
            print("[DIR]  ");
        } else {
            print("[FILE] ");
        }
        print(files[i].name);
        if (!files[i].is_dir) {
            print(" (");
            // Show size
            char size_str[16];
            int size = files[i].size;
            int j = 0;
            if (size == 0) {
                print("0");
            } else {
                while (size > 0) {
                    size_str[j++] = '0' + (size % 10);
                    size /= 10;
                }
                while (j > 0) {
                    print((char[]){size_str[--j], 0});
                }
            }
            print(" bytes)");
        }
        print("\n");
        count++;
    }
    
    if (count == 0) {
        print("  (empty)\n");
    }
}