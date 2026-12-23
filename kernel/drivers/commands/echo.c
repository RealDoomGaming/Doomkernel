#include <shell/commands.h>
#include <stdio.h>

void echo() {
    // printin a new line so the output of echo is not in the same line as the command
    printf("\n");

    uint64_t argv_idx = 1;

    while (argv_idx < command->argc) {
        // loop through the arguments of the echo and
        char *s = command->argv[argv_idx];

        // each string is its own word so we manually have to print spaces
        printf("%s ", s);

        argv_idx++;
    }

    printf("\n");
}