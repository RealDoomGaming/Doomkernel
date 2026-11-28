#ifndef __SHELL_H
#define __SHELL_H

#include <stdint.h>

void init_shell();
void buffer_clear();
uint64_t shell_handle_key(char *);

#endif