#include <shell/commands.h>
#include <shell/shell.h>

#include <stdio.h>
#include <stdlib.h>

void forward_command(int command_index) {
    // then we have a switch
    switch (command_index) {
        case CMD_HENLOS:
            // just for testing
            printf("\nValid Command henlos");
            break;
        case CMD_FAERTS:
            // just for testing
            printf("\nValid Command faerts");
            break;
        case CMD_HELP:
            help();
            break;
        case CMD_MEMINFO:
            meminfo();
            break;
        case CMD_CPUINFO:
            cpuinfo();
            break;
        case CMD_CLEAR:
            clear_cmd();
            break;
        case CMD_ECHO:
            echo();
            break;
        case CMD_LS:
            ls();
            break;
        case CMD_CAT:
            cat();
            break;
        default:
            printf("\nNot a Valid Command");
            break;
    }
}