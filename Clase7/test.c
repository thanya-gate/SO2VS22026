#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>

struct ram_info {
    unsigned long total;
    unsigned long used;
    unsigned long free;
    unsigned long cache;
    unsigned int mem_unit;
};


int main() {
    struct ram_info info;
    long ret = syscall(600, &info);
    if (ret == -1) {
        perror("Erro al llamar a la syscall");
        exit(EXIT_FAILURE);
    }

    printf("Total RAM: %lu bytes\n", info.total );
    printf("Used RAM: %lu bytes\n", info.used);
    printf("Free RAM: %lu bytes\n", info.free);
    printf("Cache RAM: %lu bytes\n", info.cache );

    struct swap_info sinfo;
    long rets = syscall(601, &sinfo);
    if (rets == -1) {
        perror("Error al llamar la syscall swap");
        return EXIT_FAILURE;
    }

    printf("Total Swap: %lu bytes\n", sinfo.total);
    printf("Used Swap: %lu bytes\n", sinfo.used);
    printf("Free Swap: %lu bytes\n", sinfo.free);
    printf("Swap Unit: %u bytes\n", sinfo.mem_unit);

    return EXIT_SUCCESS;
}