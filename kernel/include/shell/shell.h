#ifndef __SHELL_H
#define __SHELL_H

#include <stdint.h>

#define MAX_CHARS_IN_LINE 128
#define MAX_ARGUMENTS 64

typedef struct {
    char *argument;
    char *argv[MAX_ARGUMENTS];
} command_t;

void init_shell();
void buffer_clear();
uint64_t shell_handle_key(char);

#endif