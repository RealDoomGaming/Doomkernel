#include <shell/commands.h>
#include <stdio.h>
#include <globals.h>

/*
typedef struct {
    uint64_t heap_beginning;
    uint64_t heap_end;
    uint64_t memory_used;
    uint64_t last_alloc;
} meminfo;
*/

void meminfo() {
    printf("\n");
    printf("Beginning of the heap: %x\n", memory_info.heap_beginning);
    printf("End of the Heap: %x\n", memory_info.heap_end);
    printf("Heap Size: %d\n", memory_info.heap_end - memory_info.heap_beginning);
    printf("Free Heap Size: %d\n", ( memory_info.heap_end - memory_info.heap_beginning) - memory_info.memory_used);
    printf("How much memory is currently being used: %d\n", memory_info.memory_used);
    printf("Last Allocation address: %x\n", memory_info.last_alloc);
}