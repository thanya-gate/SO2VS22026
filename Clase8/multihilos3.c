#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 20
int x = 10;
pthread_mutex_t lock;

void* thread_function(void* args) {
    int thread_num = *((int*)args);
    pthread_mutex_lock(&lock);
    int local_x = x; 

    printf("El hilo %d tiene los valores x=%d y local_x=%d\n", thread_num, x, local_x);

    usleep(1); 

    if(x!=local_x) {
        printf("El hilo %d ERROR en x: x=%d, local_x=%d\n", thread_num, x, local_x);
    } else {
        printf("El hilo %d no detectó cambios en x: x=%d, local_x=%d\n", thread_num, x, local_x);
    }
 
    x++;
    pthread_mutex_unlock(&lock);
    free(args);
    return NULL;
}


int main() {
    pthread_t threads[NUM_THREADS];

    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Error al inicializar el mutex\n");
        return 1;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        int* thread_num = malloc(sizeof(int));
        *thread_num = i + 1;
        pthread_create(&threads[i], NULL, thread_function, thread_num);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&lock);
    printf("Todos los hilos han terminado.\n");


    return 0;
}   