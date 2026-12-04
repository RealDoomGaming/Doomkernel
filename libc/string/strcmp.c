#include <string.h>
#include <stdint.h>

int strcmp(char *s1, char *s2) {
    size_t s1_length = strlen(s1);
    size_t s2_length = strlen(s1);

    if (s1_length != s2_length) {
        return 0;
    }

    uint64_t idx = 0;
    while (idx < (uint64_t)s1_length) {
        uint64_t hex1 = (uint64_t)s1[idx];
        uint64_t hex2 = (uint64_t)s2[idx];

        if (hex1 != hex2) {
            return 0;
        }

        idx++;
    }

    return 1;
}