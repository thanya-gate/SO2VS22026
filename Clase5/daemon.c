#include <stdio.h> //biblioteca estandar de c
#include <stdlib.h>//proporciona funciones generales para administrar un progrma
#include <unistd.h>//contiene las declariones de fuunciones que estan relacionadas con las llamadas al sistemaa
#include <fcntl.h>//contiene las funciones para manipular archivos
#include <string.h>//permite trabajar con cadenas
#include <signal.h>//contiene las definiciones de las señales y las funciones para manejarlas

#define PROC "/proc/antivirus" //define la ruta del archivo proc
#define LOG "/tmp/daemon.log"

volatile sig_atomic_t ejecutar = 1; //variable para indicar si se debe detener el demonio

void manejador_senal(int sig) { //funcion que maneja la señal SIGTERM
    if (sig == SIGTERM) { //si la señal es SIGTERM
        ejecutar = 0; //se cambia el valor de ejecutar a 0
    }
}


void daemonizar() { //funcion que convierte el proceso en un demonio
    pid_t pid = fork(); //crea un nuevo proceso hijo

    if (pid < 0) { //para verificar si se creo
        perror("Error al crear el proceso hijo");
        exit(EXIT_FAILURE); //termina el programa con un error
    }

    if (pid > 0) { //identificar proceso padre
        exit(EXIT_SUCCESS); //termina el proceso padre con exito
    }

    if (setsid() < 0) { //crea una nueva sesion y hace que el proceso hijo sea el lider de la sesion
        exit(EXIT_FAILURE);
    }

    chdir("/");//se cambia al directorio raiz
    
    close(STDIN_FILENO); //cierra la entrada estandar
    close(STDOUT_FILENO); //cierra la salida estandar
    close(STDERR_FILENO); //cierra la salida de error estandar

    open("dev/null", O_RDWR); //abre el archivo /dev/null en modo lectura

    dup(0);
    dup(0);

}

void escribir_log(const char *mensaje) { //funcion que escribe en el archivo de log
    FILE *archivo_log = fopen(LOG, "a"); //abre el archivo de log en modo append
    if (archivo_log == NULL) { //verifica si se pudo abrir el archivo
        perror("Error al abrir el archivo de log");
        return;
    }

    fprintf(archivo_log, "%s\n", mensaje); //escribe el mensaje en el archivo de log
    fclose(archivo_log); //cierra el archivo de log
}

int leer_evento (char *buf, ssize_t size){ //funcion que lee el archivo proc y compara los valores actuales y anteriores
   // char buf[256]; //buffer para almacenar la informacion leida del archivo proc
    ssize_t n; //variable para almacenar la cantidad de bytes leidos
    int fd; //descriptor de archivo para el archivo proc

    fd = open(PROC, O_RDONLY); //llamada al sistema que abre el archivo proc en modo lectura
    if(fd < 0){ //validacion de la lectura
        perror("Error al abrir el archivo proc");
        return 1; 
    }

    n=read(fd, buf, size-1); //obtiene info del archivo proc y se almacena
    close(fd); //cierra el archivo proc
    if(n < 0){ //validacion de la lectura
        perror("Error al leer el archivo proc");
        return 1;
    }

    buf[n] = '\0'; //agrega el nulo para indicar el final de la cadena
    buf[strcspn(buf, "\n")] = '\0'; //elimina el salto de linea al final de la cadena
    //printf("Informacion detectada: %s", buf); //imprime la informacion leida del archivo proc

    return 0; 
}
int main (void){
    char actual[256];//valor actual leido en el archivo
    char anterior[256]="";//valor anterior leido en el archivo
    char mensaje[300]; //buffer para almacenar el mensaje a escribir en el archivo de log

    daemonizar(); 

    signal(SIGTERM, manejador_senal); //registra la funcion manejador_senal para la señal SIGTERM

    escribir_log("Demonio iniciado"); 
    while(ejecutar){ 
        if(leer_evento(actual, sizeof(actual)) == 0){ //llamada a la funcion leer_evento
            if(strcmp(actual, "Ninguno") != 0&& 
            strcmp(actual, anterior) != 0){ //si el valor actual es diferente a "Ninguno" y diferente al valor anterior
                escribir_log("Se ha detectado un nuevo evento:"); //escribe en el archivo de log
                snprintf(mensaje, sizeof(mensaje), "Se ha detectado un nuevo evento: %s", actual); //forma el mensaje
                //printf("Se ha detectado un nuevo evento: %s\n", actual); //imprime el valor actual
                //fflush(stdout); //limpia el buffer de salida estandar
                escribir_log(mensaje); //escribe el valor actual en el archivo de log
                strcpy(anterior, actual); //copia el valor actual al valor anterior
            }
        }
        sleep(1); //espera 5 segundos antes de la siguiente lectura
    }
    escribir_log("Demonio detenido"); 

    return 0;

}