#include <shell/commands.h>
#include <stdio.h>

void cpuinfo() {
    // in here we want to get a bunch of information from the cpu
    // we can do this by executing the cpuid instruction with different numbers called leafs
    // we get an answer back in 4 registers in each are 4 characters in hex
    // once we get them back we can use them

    // __asm__ volatile("inb %1, %0" : "=a"(ret) : "Nd"(port));
    
}