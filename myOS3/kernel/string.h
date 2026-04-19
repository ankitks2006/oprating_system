#ifndef STRING_H
#define STRING_H

// String function declarations
int strlen(const char* str);
int strcmp(const char* a, const char* b);
int strncmp(const char* s1, const char* s2, int n);
void strcpy(char* dest, const char* src);
void strcat(char* dest, const char* src);

#endif