#include <stdio.h> //biblioteca estandar de c
#include <stdlib.h>//proporciona funciones generales para administrar un progrma
#include <unistd.h>//contiene las declariones de fuunciones que estan relacionadas con las llamadas al sistemaa
#include <fcntl.h>//contiene las funciones para manipular archivos
#include <string.h>//permite trabajar con cadenas
#include <signal.h>//contiene las definiciones de las señales y las funciones para manejarlas


#include <arpa/inet.h>//convierte direcciones de red a direcciones de host y viceversa para la comunicacion en la red
#include <pthread.h>//permite trabajar con hilos
#include <sys/socket.h>//permite trabajar con sockets
#include <sys/select.h>//espera actividad del socket y permite manejar multiples sockets a la vez
#include <sys/time.h>//define los tiempos de espera
#include <openssl/sha.h>//calcular sha-1
#include <openssl/evp.h>//codificar en base64


#define PROC "/proc/antivirus" //define la ruta del archivo proc
#define LOG "/tmp/daemon.log"
#define PUERTO 8080 //define el puerto para la comunicacion con el cliente
#define GUID "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"

volatile sig_atomic_t ejecutar = 1; //variable para indicar si se debe detener el demonio
int cliente_ws =-1;
pthread_mutex_t lock_ws = PTHREAD_MUTEX_INITIALIZER; //inicializa el mutex para proteger el acceso al socket del cliente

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

    int fd = open("dev/null", O_RDWR);

    if (fd >= 0) {
        dup2(fd, STDIN_FILENO);
        dup2(fd, STDOUT_FILENO);
        dup2(fd, STDERR_FILENO);
        if (fd > STDERR_FILENO) {
            close(fd);
        }
    } 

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

//funcion para enviar datos al cliente
int enviar_datos(int fd, const void *datos, size_t len) {
    const char *p =datos;

    while (len > 0) {
        ssize_t n = send(fd, p, len, MSG_NOSIGNAL);

        if (n <= 0) {
            return -1; // Error al enviar datos
        }

        p += n;// Avanza el puntero de datos
        len -= n;//reduce la longitud restante
    }
    return 0;
}

int handshake(int fd){
    char req[4096];
    char key[128];
    char respuesta[256];

    ssize_t n = recv(fd, req, sizeof(req) - 1, 0);
    if (n <= 0) 
        return -1; // Error al recibir datos

    req[n] = '\0'; // Asegura que la cadena esté terminada en nulo

    char *k = strstr(req, "Sec-WebSocket-Key: ");

    if (!k) 
        return -1; // No se encontró la clave

    if(sscanf(k + strlen("Sec-WebSocket-Key:"), "%127s", key) != 1) 
        return -1; // Error al extraer la clave

    char combinado[256];
    snprintf(combinado, sizeof(combinado), "%s%s", key, GUID);

    unsigned char sha[SHA_DIGEST_LENGTH];
    SHA1((unsigned char *)combinado, strlen(combinado), sha);

    char accept_key[64]={0};

    EVP_EncodeBlock((unsigned char *)accept_key, sha, SHA_DIGEST_LENGTH);

    int len =snprintf(respuesta, sizeof(respuesta),
             "HTTP/1.1 101 Switching Protocols\r\n"
             "Upgrade: websocket\r\n"
             "Connection: Upgrade\r\n"
             "Sec-WebSocket-Accept: %s\r\n\r\n", accept_key);

    return enviar_datos(fd, respuesta, len);

}

int enviar_websocket(int fd, const char *mensaje) {
    size_t len = strlen(mensaje);
    unsigned char cabecera[4];
    size_t tam_cabecera;

    cabecera[0] = 0x81; // FIN + opcode (text frame)

    if (len < 126) {
        cabecera[1] = len;
        tam_cabecera = 2;
    } 
    
    else if (len <= 65535) {
        cabecera[1] = 126;
        cabecera[2] = (len >> 8) & 0xFF;
        cabecera[3] = len & 0xFF;
        tam_cabecera = 4;
    } 
    else {
        return -1; // Mensaje demasiado largo
    }

    if (enviar_datos(fd, cabecera, tam_cabecera) < 0) {
        return -1; // Error al enviar el encabezado
    }


    // Enviar el mensaje
    return enviar_datos(fd, mensaje, len); // Enviar el mensaje
}


void escapar_json(const char *entrada, char *salida, size_t tam_salida) {
    size_t j = 0;
        for (size_t i = 0; entrada[i] != '\0'; i++) {
        char c = entrada[i];

        if (c == '"' || c == '\\') {
            if (j + 2 >= tam_salida) break;
            salida[j++] = '\\';
            salida[j++] = c;
        }
        else if ((unsigned char)c < 32) {
            continue;
        }
        else {
            if (j + 1 >= tam_salida) break;
            salida[j++] = c;
        }
    }

    salida[j] = '\0';
    
}


void *hilo_websocket(void *arg) { 
    (void)arg;
    int srv = socket(AF_INET, SOCK_STREAM, 0);

    if (srv < 0) {
        perror("Error al crear el socket");
        return NULL;
    }
    int op = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &op, sizeof(op));

    struct sockaddr_in dir={0};
    dir.sin_family = AF_INET;
    dir.sin_addr.s_addr = htonl(INADDR_ANY);

    dir.sin_port = htons(PUERTO);

    if (bind(srv, (struct sockaddr *)&dir, sizeof(dir)) < 0 || listen(srv,5) < 0) {

        escribir_log("Error al enlazar el socket");
        close(srv);
        return NULL;
    }

    escribir_log("Servidor WebSocket iniciado en el puerto 8080");

    while(ejecutar) {
        fd_set lectura;
        FD_ZERO(&lectura);
        FD_SET(srv, &lectura);
        
        struct timeval tiempo = {1, 0}; // 1 segundo de espera

        int listo = select(srv + 1, &lectura, NULL, NULL, &tiempo);

        if (listo <= 0) 
            continue; // Timeout o error
        
        int c = accept(srv, NULL, NULL);


        if (c < 0) 
            continue;

        struct timeval timeout = {3, 0};

        setsockopt(c, SOL_SOCKET, SO_RCVTIMEO,&timeout, sizeof(timeout));

        if (handshake(c) == 0) {
            pthread_mutex_lock(&lock_ws);
            if (cliente_ws > 0) {
                close(cliente_ws); // Cierra la conexión anterior si existe
            }
            cliente_ws = c; // Guarda el descriptor del cliente WebSocket
            pthread_mutex_unlock(&lock_ws);

            escribir_log("Cliente WebSocket conectado");
        } 
        else {
            close(c); // Cierra la conexión si el handshake falla
        }
            
    }

    close(srv);
    return NULL;

}


int main (void){
    char actual[256];//valor actual leido en el archivo
    char anterior[256]="";//valor anterior leido en el archivo
    char mensaje[300]; //buffer para almacenar el mensaje a escribir en el archivo de log

    char ruta_json[256]; //buffer para almacenar la ruta del archivo json
    char json[700];

    daemonizar(); 

    signal(SIGTERM, manejador_senal); //registra la funcion manejador_senal para la señal SIGTERM
    signal(SIGPIPE, SIG_IGN); //ignora la señal SIGPIPE para evitar que el demonio se cierre al enviar datos a un cliente desconectado


    pthread_t hilo; //hilo para el servidor websocket

    if (pthread_create(&hilo, NULL, hilo_websocket, NULL) != 0) {
        escribir_log("Error al crear el hilo del servidor WebSocket");
        return EXIT_FAILURE;
    }



    escribir_log("Demonio iniciado"); 
    while(ejecutar){ 
        if(leer_evento(actual, sizeof(actual)) == 0){ //llamada a la funcion leer_evento
            if(strcmp(actual, "Ninguno") != 0&& 
            strcmp(actual, anterior) != 0){ //si el valor actual es diferente a "Ninguno" y diferente al valor anterior
                //escribir_log("Se ha detectado un nuevo evento:"); //escribe en el archivo de log
                snprintf(mensaje, sizeof(mensaje), "Se ha detectado un nuevo evento: %s", actual); //forma el mensaje
                //printf("Se ha detectado un nuevo evento: %s\n", actual); //imprime el valor actual
                //fflush(stdout); //limpia el buffer de salida estandar
                escribir_log(mensaje); //escribe el valor actual en el archivo de log
                
                escapar_json(actual, ruta_json, sizeof(ruta_json)); //escapa los caracteres especiales del valor actual

                snprintf(json,sizeof(json),"{\"tipo\": \"binario\", "
                                            "\"ruta\": \"%s\", "
                                            "\"severidad\":\"LOW\"}", 
                                            ruta_json); //forma el mensaje en formato json

                pthread_mutex_lock(&lock_ws);
                if (cliente_ws >= 0) {
                    if (enviar_websocket(cliente_ws, json) < 0) {
                        escribir_log("Error al enviar mensaje al cliente WebSocket");
                        close(cliente_ws);
                        cliente_ws = -1; // Marca el cliente como desconectado
                        escribir_log("Cliente WebSocket desconectado");
                    }
                }

                pthread_mutex_unlock(&lock_ws);

                strcpy(anterior, actual); //copia el valor actual al valor anterior

            }
        }




        sleep(1); //espera 5 segundos antes de la siguiente lectura


    }

        pthread_mutex_lock(&lock_ws);
        if (cliente_ws >= 0) {
            close(cliente_ws); // Cierra la conexión WebSocket si está abierta
            cliente_ws = -1; // Marca el cliente como desconectado
        }

        pthread_mutex_unlock(&lock_ws);
        

    pthread_join(hilo, NULL); //espera a que el hilo termine


    escribir_log("Demonio detenido"); 

    return 0;

}