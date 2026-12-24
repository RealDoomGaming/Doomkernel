#include <shell/commands.h>
#include <fs/fs.h>
#include <stdio.h>

void cat() {
    printf("\n");

    char *file_name = command->argv[1];

    // initrd_entry_t *fs_read(char*);
    initrd_entry_t *fs_entry = fs_read(file_name);

    if (!fs_entry) {
        printf("Not a valid filename.\n");
        return;
    }

    // void *fs_get_data(initrd_entry_t *entry);
    uint8_t *data = (uint8_t *)fs_get_data(fs_entry);

    uint32_t idx = 0;
    while (idx < fs_entry->size) {
        printf("%c", data[idx]);

        idx++;
    }

    printf("\n");
}