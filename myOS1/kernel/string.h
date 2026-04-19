// #ifndef STRING_H
// #define STRING_H

// int strlen(const char* s);
// int strcmp(const char* a, const char* b);
// int strncmp(const char* a, const char* b, int n);

// #endif

#ifndef STRING_H
#define STRING_H

// Returns length of string
int strlen(const char* s);

// Compares two strings
int strcmp(const char* a, const char* b);

// Compares first n characters of two strings
int strncmp(const char* a, const char* b, int n);

// Copies src to dest
void strcpy(char* dest, const char* src);

// Appends src to end of dest
void strcat(char* dest, const char* src);

#endif

