#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

struct args {
    int numero_hilo;
    char* cadena;
};

void* thread_function(void* input) {
    struct args* datos = (struct args*)input;
    printf("El  %s esta listo para ejecutarse\n", datos->cadena);
    printf("El hilo %d esta ejecutando\n", datos->numero_hilo);
    sleep(5); // Simula un trabajo que tarda 5 segundos
    printf("El trabajo ha terminado\n");

    return NULL;
}


int main() {
    pthread_t thread;
    char cadena[]="hola mundo";
    int err;


    struct args myArgs;
    myArgs.cadena=cadena;
    myArgs.numero_hilo=24;

    err=pthread_create(&thread, NULL, thread_function, &myArgs);
    if (err) {
        printf("Error al crear el hilo %d\n", err);
        return 1;
    }

    printf("Esperando a que el hilo termine...\n");
    pthread_join(thread, NULL);

    printf("El hilo ha terminado.\n");
    return 0;
}   