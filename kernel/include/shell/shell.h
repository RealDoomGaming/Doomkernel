#ifndef __SHELL_H
#define __SHELL_H

#include <stdint.h>

#define MAX_CHARS_IN_LINE 128
#define MAX_ARGUMENTS 64

typedef struct {
    // we dont need a seperate argument for the command here because argv[0] points to the command
    char *argv[MAX_ARGUMENTS];
    // but we do need to know how many arguments there are
    uint64_t argc;
} command_t;

void init_shell();
void buffer_clear();
uint64_t shell_handle_key(char);

#endif