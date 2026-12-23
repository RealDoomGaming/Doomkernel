#include <shell/shell.h>
#include <video/vbe.h>
#include <shell/tokenizer.h>
#include <shell/commands.h>

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

// the buffer for each character in each line
static char line_buffer[MAX_CHARS_IN_LINE+1];
// the counter how much we saved in the buffer already
static uint64_t length;

void buffer_clear();

command_t *command;

void init_shell() {
    command = (command_t*)malloc(sizeof(command_t));
    buffer_clear();
}

void print_promt() {
    // in this function we just print the prompt
    const char *prompt = "\nDOOMKERNEL> ";
    
    uint64_t idx = 0;
    while (prompt[idx] != '\0') {
        vbe_write(prompt[idx]);
        idx++;
    }
}

uint64_t buffer_add_char(char c) {
    // if we have still space in the buffer we add stuff to it
    if (length < MAX_CHARS_IN_LINE) {
        memcpy(&line_buffer[length], &c, sizeof(char));
        // increase length of buffer
        length++;
        return 1;
    }

    return 0;
}

void buffer_clear() {
    // in this function we want to clear the buffer and reset its length
    for (uint64_t i = 0; i < MAX_CHARS_IN_LINE; i++) {
        line_buffer[i] = (char)' ';
    }

    length = 0;
    print_promt();
}

// redundant function (will keep around tho)
/*
char *get_command(command_t *command) {
    // here we will get the comment so the first part from the input
    // so we start reading the stuff from the line buffer until '\0'
    char *command_string;
    
    uint64_t offset = 0;
    // argv[0] is the command itself
    while((char)(command->argv[0][offset]) != '\0') {
        // printf("%c", (char)command->argv[0][offset]);
        command_string[offset] = (char)command->argv[0][offset];
        offset++;
    }

    command_string[offset++] = '\0';
    return command_string;
}
*/

int handle_command(command_t *command) {
    // handle handle
    tokenize(command, line_buffer);
    char *gotten_command = command->argv[0];

    uint64_t command_index = -1;
    uint8_t found = 0;
    uint64_t idx = 0;
    while (idx < COMMANDS && found == 0) {
        //  memcmp(const char* string1, const char* string2, size_t s1_len)
        if (strcmp(gotten_command, valid_commands[idx]) == 1) {
            found = 1;
            command_index = idx;
        }

        idx++;
    }

    return command_index;
}

uint64_t shell_handle_key(char c) {
    if (c == '\n') {
        // create new command_t struct
        free(command);
        command = (command_t*)malloc(sizeof(command_t));

        // do something with the command in the future
        int command_index = handle_command(command);
        // forward the command so we call the right function
        forward_command(command_index);
        // and then clear the buffer
        buffer_clear();
        return 0;
    }

    // we check if we could even add the character to the buffer
    uint64_t added_sucessfully = buffer_add_char(c);

    // and if we could add them then we can say the function in the kernel
    // to also write this character
    if (added_sucessfully == 1) {
        return 1;
    } 

    // but else we tell it to not write it
    return 0;
}