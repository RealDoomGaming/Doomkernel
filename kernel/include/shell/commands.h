#ifndef __COMMANDS_H
#define __COMMANDS_H

#include <stdint.h>
#include <shell/shell.h>

typedef enum {
    CMD_HENLOS = 0,
    CMD_FAERTS = 1, 
    CMD_HELP = 2,
    CMD_MEMINFO = 3,
    CMD_CPUINFO = 4,
    CMD_CLEAR = 5,
    CMD_ECHO = 6,
    CMD_LS = 7,
    CMD_CAT = 8,
} command_id_t;

void forward_command(int);

// the command struct where we save the command to
extern command_t *command;

// the commands of the shell
void help();
void meminfo();
void cpuinfo();
void clear_cmd();
void echo();
void ls();
void cat();

// registers for the cpuinfo so I can save data I get back
typedef struct {
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
} registers_t;

#endif