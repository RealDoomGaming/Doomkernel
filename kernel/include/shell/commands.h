#ifndef __COMMANDS_H
#define __COMMANDS_H

#include <stdint.h>

typedef enum {
    CMD_HENLOS = 0,
    CMD_FAERTS = 1, 
} command_id_t;

void forward_command(int);

#endif