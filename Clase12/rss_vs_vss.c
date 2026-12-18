#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void print_memory_info(const char *label) {
    char buffer[256];


    FILE *fp = fopen("/proc/self/status", "r");
    if (!fp) {
        perror("Error al abrir /proc/self/status");
        return;
    }

    printf("%s:\n", label);

    while (fgets(buffer, sizeof(buffer), fp)) {
         if (strncmp(buffer, "VmRSS:", 6) == 0 || strncmp(buffer, "VmSize:", 7) == 0) {
             printf("%s: %s", label, buffer);
         }
    }

    fclose(fp);


}

int main() {
    printf("PID del proceso inicial: %d\n", getpid());

    print_memory_info("Estado inicial de memoria");

    size_t size = 100 * 1024 * 1024; // 100 MB

    char *mem = malloc(size);
    if (!mem) {
        perror("Error al asignar memoria");
        return 1;
    }

    print_memory_info("Después de asignar memoria");

    memset(mem, 1, size); // Inicializa la memoria para asegurar que se asigne físicamente
    print_memory_info("Después de inicializar memoria");

    free(mem);
    print_memory_info("Después de liberar memoria");


    return 0;
}