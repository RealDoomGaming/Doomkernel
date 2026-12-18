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

void print_registers() {
    print_register(cpuinfo_registers.ebx);
    print_register(cpuinfo_registers.edx);
    print_register(cpuinfo_registers.ecx);
}

void print_register_hex(uint32_t value) {
    printf("%x", value);
}

void print_registers_hex(uint64_t leaf) {
    get_cpuinfo_leaf(leaf);

    print_register_hex(cpuinfo_registers.eax);
    print_register_hex(cpuinfo_registers.ebx);
    print_register_hex(cpuinfo_registers.edx);
    print_register_hex(cpuinfo_registers.ecx);
}

void print_cpuinfo(uint64_t leaf) {
    get_cpuinfo_leaf(leaf);

    print_registers();
}

void cpuinfo() {
    // in here we want to get a bunch of information from the cpu
    // we can do this by executing the cpuid instruction with different numbers called leafs
    // we get an answer back in 4 registers in each are 4 characters in hex
    // once we get them back we can use them

    printf("\nCPU Info: \n");

    printf("Name: ");
    print_cpuinfo(0);
    printf("\n");

    printf("Family: ");
    print_registers_hex(1);
}