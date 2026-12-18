#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <sys/resource.h> //permite consultar eventos de recursos de procesos en especial sobre sus fallos de pagina

void print_page_faults(const char *mensaje) {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);

    printf("%s: Fallos de página menores: %ld\n", mensaje, usage.ru_minflt);
}


int main() {
    printf("Ejemplo de fallo de página\n");

    print_page_faults("1. Al iniciar el programa");

    long size = 100 * 1024 * 1024; // 100 MB
    char *memoria = (char *)malloc(size);


    if (memoria == NULL) {
        perror("Error al asignar memoria");
        return 1;
    }

    print_page_faults("2. Después de malloc (asignación virtual)");

    printf("Accediendo a la memoria asignada...\n");

    for (long i = 0; i < size; i += 4096) { // Acceder a cada página (4KB)
        memoria[i] = 'A'; // Esto debería causar fallos de página
    }

    print_page_faults("3. Después de acceder a la memoria");

    free(memoria);

    return 0;
}
