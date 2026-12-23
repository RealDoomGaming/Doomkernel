#include <shell/commands.h>
#include <fs/fs.h>
#include <stdio.h>

void ls() {
    printf("\n");
    uint32_t file_count = amount_of_files();

    uint32_t idx = 0;
    initrd_entry_t *current_entry;
    while (idx < file_count) {
        current_entry = get_entry(idx);
        printf("%s: %d bytes\n", current_entry->name, current_entry->size);
        idx++;
    }
}