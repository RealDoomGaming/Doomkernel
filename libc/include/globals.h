#ifndef __GLOBALS_H
#define __GLOBALS_H

#include <stdint.h>

typedef enum {
    STATE_VBE, STATE_VGA
} output_state;

// struct for the memory ingo
typedef struct {
    uint64_t heap_beginning;
    uint64_t heap_end;
    uint64_t memory_used;
    uint64_t last_alloc;
} meminfo_t;

extern meminfo_t memory_info;

extern output_state DISPLAY_STATE;

void set_VBE();
void set_VGA();


#endif