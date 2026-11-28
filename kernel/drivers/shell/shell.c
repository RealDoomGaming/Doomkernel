#include <shell/shell.h>
#include <video/vbe.h>

#include <stdint.h>
#include <string.h>

#define MAX_CHARS_IN_LINE 128

// the buffer for each character in each line
static char *line_buffer[MAX_CHARS_IN_LINE];
// the counter how much we saved in the buffer already
static uint64_t length;

void buffer_clear();

void init_shell() {
    buffer_clear();
}

void print_promt() {
    // in this function we just print the prompt
    const char prompt = "DOOMKERNEL> ";
    
    uint64_t idx = 0;
    while (prompt[idx] != '\0') {
        vbe_write(prompt[idx]);
        idx++;
    }
}

void buffer_add_char(char *c) {
    // if we have still space in the buffer we add stuff to it
    if (length < MAX_CHARS_IN_LINE) {
        memcpy(line_buffer[length, c, sizeof(char)]);
        // increase length of buffer
        length++;
    }
}

void buffer_clear() {
    // in this function we want to clear the buffer and reset its length
    for (uint64_t i = 0; i < MAX_CHARS_IN_LINE; i++) {
        line_buffer[i] = '';
    }

    length = 0;
    print_promt();
}

void shell_handle_key(char *c) {
    
}