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

void print_registers_normal_order(uint64_t leaf) {
    get_cpuinfo_leaf(leaf);

    print_register(cpuinfo_registers.eax);
    print_register(cpuinfo_registers.ebx);
    print_register(cpuinfo_registers.ecx);
    print_register(cpuinfo_registers.edx);
}

void print_cpuinfo(uint64_t leaf) {
    get_cpuinfo_leaf(leaf);

    print_registers();
}

void print_leaf_one() {
    get_cpuinfo_leaf(1);

    // this doesnt work => print_register(cpuinfo_registers.eax);
    // the family of the cpu are the bits 11:8
    const int32_t family = (cpuinfo_registers.eax >> 8) & 0xF;
    // the model of the cpu are bits 7:4
    const uint32_t model = (cpuinfo_registers.eax >> 4) & 0xF;
    // the stepping of the cpu are bits 3:0
    const uint32_t stepping = cpuinfo_registers.eax & 0xF;
    // the extended model are bits 19:16
    const uint32_t extended_model = (cpuinfo_registers.eax >> 16) & 0xF;
    // the extended family are bits 27:20
    const uint32_t extended_family = (cpuinfo_registers.eax >> 20) & 0xFF;
    // the hypervisor is bit 31 of the ECX
    const uint32_t hypervisor = (cpuinfo_registers.ecx >> 31); 

    // now to printing everything
    // firstly printin the family
    printf("Family: ");
    if (family == 15) {
        printf("%d\n", family + extended_family);
    }
    // then the model
    printf("Model: ");
    if (family == 15 || family == 6) {
        printf("%d\n", (extended_model << 4) + model);
    }
    // then we print the stepping
    printf("Stepping: %d\n", stepping);

    printf("Vendor: ");

    const uint32_t first_leaf = 2147483648;
    const uint32_t second_leaf = 2147483650;
    const uint32_t thrid_leaf = 2147483651;
    const uint32_t last_leaf = 2147483652;

    get_cpuinfo_leaf(first_leaf);
    if (cpuinfo_registers.eax >= last_leaf) {
        // has a brand string so we get it one leaf at a time
        print_registers_normal_order(second_leaf);
        print_registers_normal_order(thrid_leaf);
        print_registers_normal_order(last_leaf);
    }
    printf("\n");

    // hypervisor stuff
    printf("Hypervisor: %s\n", hypervisor == 1 ? "yes" : "no");

    // long mode stuff
    const uint32_t long_mode_leaf = 2147483649;
    get_cpuinfo_leaf(long_mode_leaf);
    // mask which turns every other bit we dont need to 0
    uint32_t mask = 1;
    const uint32_t long_mode = (cpuinfo_registers.edx >> 29) & mask;
    printf("Long Mode: %s\n", long_mode == 1 ? "yes" : "no");

    const uint32_t address_size_leaf = 2147483656;
    get_cpuinfo_leaf(address_size_leaf);
    // the physicall address are the first 8 bits
    const uint32_t physical_address = cpuinfo_registers.eax & 0xFF;
    // the virtual adress are the other 8 bits
    const uint32_t virtual_address = (cpuinfo_registers.eax >> 8) & 0xFF;
    // and then we print both addresses
    printf("Physical Address: %d\n", physical_address);
    printf("Virtual Address: %d\n", virtual_address);
}

void cpuinfo() {
    // in here we want to get a bunch of information from the cpu
    // we can do this by executing the cpuid instruction with different numbers called leafs
    // we get an answer back in 4 registers in each are 4 characters in hex
    // once we get them back we can use them

    printf("\nCPU Info: \n");

    // the vendor name we get from leaf 0
    printf("Vendor: ");
    print_cpuinfo(0);
    printf("\n");

    // here we print everything from the cpu leaf 1
    print_leaf_one();
}