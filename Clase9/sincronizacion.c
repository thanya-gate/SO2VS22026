#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>//permite cualquier operacion relacionada con semaforos

#define NUM_THREADS 5

//recursos compartidos
int registro_impresiones=0;
//semaforo para proteger el recurso compartido
pthread_mutex_t mutex_registro;
sem_t semaforo_accesos;


void* funcion_hilo(void* args){

    int id_hilo = *((int*)args);

    printf("Hilo %d: Intentando acceder al servidor...\n", id_hilo);
    sem_wait(&semaforo_accesos); 
    printf("Hilo %d: Acceso concedido al servidor.\n", id_hilo);

    sleep(2);

    pthread_mutex_lock(&mutex_registro);
    printf("Hilo %d: Registrando impresión (Se encuentra en la sección critica)\n", id_hilo);
    int temporal = registro_impresiones;
    temporal++;
    sleep(2);
    registro_impresiones = temporal;
    printf("Hilo %d: Registro de impresión actualizado a %d\n", id_hilo, registro_impresiones);
    pthread_mutex_unlock(&mutex_registro);
    printf("Hilo %d: Saliendo del servidor.\n", id_hilo);
    sem_post(&semaforo_accesos);

    return NULL;



}

int main() {
    pthread_t hilos[NUM_THREADS];   

    pthread_mutex_init(&mutex_registro, NULL);
    //semaforo permite 2 accesos concurrentes
    sem_init(&semaforo_accesos, 0, 2); 

    for(int i=0; i<NUM_THREADS; i++){
        int *id = malloc(sizeof(int));
        *id = i+1;
        pthread_create(&hilos[i], NULL, funcion_hilo, id);
    }

    for(int i=0; i<NUM_THREADS; i++){
        pthread_join(hilos[i], NULL);
    }

    pthread_mutex_destroy(&mutex_registro);
    sem_destroy(&semaforo_accesos);

    printf("Todos los hilos han terminado. Registro final de impresiones: %d\n", registro_impresiones);

    return 0;

    
}

