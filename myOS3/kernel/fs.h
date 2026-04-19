#ifndef FS_H
#define FS_H

// Declare the variables as extern so kernel.c can use them
extern int file_count;
extern char current_dir[];

// Function declarations
void fs_init();
void create_file(char* name, char* content);
void create_directory(char* name);
void list_files();

#endif