#include <shell/tokenizer.h>
#include <shell/shell.h>

#include <stdint.h>

uint64_t skip_spaces(char line_buffer[MAX_CHARS_IN_LINE+1], uint64_t start_idx) {
    uint64_t end_idx = start_idx;

    while (line_buffer[end_idx] == ' ' && line_buffer[end_idx] != '\0') {
        line_buffer[end_idx] = '\0';
        end_idx++;
    }

    return end_idx;
}


void tokenize(command_t *command_struct, char line_buffer[MAX_CHARS_IN_LINE+1]) {
    // we go through the line buffer and save the command (first word), replace every space with '\0' and every space after it
    // and we also save the start of each word so we can later read the commands from memory

    uint64_t idx = 0;
    uint64_t argv_idx = 0;
    while (line_buffer[idx] != '\0' && argv_idx < MAX_ARGUMENTS) {
        // the first thing we save has to be a character from the command
        if (argv_idx == 0) {
            // we could put these three lines into a function but I am too lazy rn :3
            idx = skip_spaces(line_buffer, idx);
            command_struct->argv[argv_idx] = &line_buffer[idx];
            argv_idx++;
        }

        if (line_buffer[idx] == '\0') {
            continue;
        }


        if (line_buffer[idx] == ' ') {
            idx = skip_spaces(line_buffer, idx);
            command_struct->argv[argv_idx] = &line_buffer[idx];
            argv_idx++;
        } else {
            idx++;
        }
    }

    line_buffer[idx++] = '\0';
    command_struct->argc = argv_idx-1;
}