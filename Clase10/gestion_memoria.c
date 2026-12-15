#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMAÑO_BLOQUE 1024 //variale global para tamaño de bloque 1kb 

//ejemplo de uso de malloc y free
//malloc reserva un bloque de memoria en el heap y devuelve un puntero a la primera dirección de memoria del bloque reservado
void ejemplo_malloc_free() {
    printf("=== MALLOC y FREE ===\n");
    
    int *array = (int *)malloc(TAMAÑO_BLOQUE * sizeof(int));//declaracion de un puntero de la variable que almacena una direccion de memoria
    //malloc(cantidad de bytes);
    //cuantos bytes ocupa un tipo de dato
    // TAMAÑO_BLOQUE * sizeof(int) = 1024 * 4 = 4096 bytes

    if (array == NULL) {
        printf("Error: No hay memoria disponible\n");
        return;
    }
    
    //cuantos bytes se han asignado y la direccion de memoria
    printf("Asignadas %d bytes en 0x%p\n", TAMAÑO_BLOQUE * (int)sizeof(int), (void *)array);
    
    //usar la memoria
    for (int i = 0; i < 10; i++) {
        //almacena un valor en la posición correspondiente del arreglo
        array[i] = i * 2;
        printf("array[%d] = %d\n", i, array[i]);
    }
    
    //liberar memoria se hace cada vez que se termina de usar la memoria asignada
    free(array);
    array = NULL;  // Buena práctica: NULL después de free
    printf("Memoria liberada\n\n");
}

//ejemplo de uso de calloc
//calloc reserva un bloque de memoria en el heap y lo inicializa a cero, devuelve un puntero a la primera dirección de memoria del bloque reservado
void ejemplo_calloc() {
    printf("=== CALLOC (inicializa a 0) ===\n");
    
    int *datos = (int *)calloc(10, sizeof(int));
    //calloc(cantidad_elementos, tamaño_de_cada_elemento);
    if (datos == NULL) {
        printf("Error: No hay memoria disponible\n");
        return;
    }
    
    //recorrer y mostrar todos los datos asignados, todos deben ser 0
    printf("Datos asignados (ya están inicializados a 0):\n");
    for (int i = 0; i < 10; i++) {
        printf("datos[%d] = %d\n", i, datos[i]);
    }
    
    free(datos);
    printf("Memoria liberada\n\n");
}

//ejemplo de uso de realloc
//realloc redimensiona un bloque de memoria previamente asignado con malloc o calloc
void ejemplo_realloc() {
    printf("=== REALLOC (redimensiona memoria) ===\n");
    
    // Asignar 10 elementos
    int *buffer = (int *)malloc(10 * sizeof(int));
    printf("Buffer inicial: 10 elementos en 0x%p\n", (void *)buffer);
    
    for (int i = 0; i < 10; i++) {
        buffer[i] = i;
    }
    
    // Redimensionar a 20 elementos
    int *temp = (int *)realloc(buffer, 20 * sizeof(int));
    //realloc(puntero_a_memoria, nuevo_tamaño_en_bytes);
    if (temp != NULL) {
        buffer = temp;
        printf("Buffer redimensionado a 20 elementos en 0x%p\n", (void *)buffer);
        
        // Llenar los nuevos elementos
        for (int i = 10; i < 20; i++) {
            buffer[i] = i * 10;
        }
        
        printf("Primeros 20 elementos:\n");
        for (int i = 0; i < 20; i++) {
            printf("%d ", buffer[i]);
        }
        printf("\n");
    }
    
    free(buffer);
    printf("Memoria liberada\n\n");
}

void ejemplo_fuga_memoria() {
    printf("=== DEMOSTRACIÓN: FUGA DE MEMORIA (INCORRECTO) ===\n");
    
    // ESTO ES UN ERROR - se pierde la referencia
    int *fuga = (int *)malloc(1000);
    printf("Asignada memoria en 0x%p\n", (void *)fuga);
    
    fuga = NULL;  // ¡PERDIMOS LA REFERENCIA! La memoria no se puede liberar
    //reemplazamos el puntero con NULL, por lo que ya no podemos liberar la memoria asignada previamente
    printf("FUGA: No se puede liberar la memoria asignada\n");
    printf("La memoria sigue ocupada en el heap hasta que termina el programa\n\n");
}

int main(int argc, char *argv[]) {
    int habilitar_leak = 0;

    if (argc > 1 && strcmp(argv[1], "leak") == 0) {
        habilitar_leak = 1;
    }

    ejemplo_malloc_free();
    ejemplo_calloc();
    ejemplo_realloc();

    if (habilitar_leak) {
        ejemplo_fuga_memoria();
    }

    return 0;
}