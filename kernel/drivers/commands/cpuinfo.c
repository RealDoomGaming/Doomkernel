#include <shell/commands.h>
#include <stdio.h>

registers_t cpuinfo_registers = {0};

void get_cpuinfo_leaf(uint32_t leaf) {
    // __asm__ volatile("inb %1, %0" : "=a"(ret) : "Nd"(port));
    uint32_t eax = leaf, ebx = 0, ecx = 0, edx = 0;

    __asm__ volatile("cpuid" : "+a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx));

    cpuinfo_registers.eax = eax;
    cpuinfo_registers.ebx = ebx;
    cpuinfo_registers.ecx = ecx;
    cpuinfo_registers.edx = edx;
}

void print_register(uint32_t value) {
    char char1, char2, char3, char4;

    char1 = value >> 0;
    char2 = value >> 8;
    char3 = value >> 16;
    char4 = value >> 24;

    printf("%c%c%c%c", char1, char2, char3, char4);
}

void cpuinfo() {
    // in here we want to get a bunch of information from the cpu
    // we can do this by executing the cpuid instruction with different numbers called leafs
    // we get an answer back in 4 registers in each are 4 characters in hex
    // once we get them back we can use them

    printf("\nCPU Info:\n");
    get_cpuinfo_leaf(0);
    print_register(cpuinfo_registers.ebx);
    print_register(cpuinfo_registers.edx);
    print_register(cpuinfo_registers.ecx);
}