#ifndef __TOKENIZER_H
#define __TOKENIZER_H

#include <shell/shell.h>

void tokenize(command_t *, char line_buffer[MAX_CHARS_IN_LINE+1]);

#endif