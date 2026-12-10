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

    return EXIT_SUCCESS;
}