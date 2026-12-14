#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* thread_function(void* name) {
    printf("El  %s esta listo para ejecutarse\n", (char*)name);
    sleep(5); // Simula un trabajo que tarda 5 segundos
    printf("El %s ha terminado\n", (char*)name);
    return NULL;
}


int main() {
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, thread_function, "Hilo 1");
    pthread_create(&thread2, NULL, thread_function, "Hilo 2");

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Ambos hilos han terminado.\n");
    return 0;
}   