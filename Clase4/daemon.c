/* PASO 2: repetir la lectura cada segundo y avisar SOLO cuando cambie. */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define PROC_PATH "/proc/antivirus"

/* Lee /proc/antivirus en 'buf' (sin el salto de linea). Devuelve 0 si pudo. */
int leer_evento(char *buf, size_t size)
{
	ssize_t n;
	int fd = open(PROC_PATH, O_RDONLY);

	if (fd < 0)
		return -1;
	n = read(fd, buf, size - 1);
	close(fd);
	if (n < 0)
		return -1;

	buf[n] = '\0';
	buf[strcspn(buf, "\n")] = '\0';          /* quitar el '\n' del final */
	return 0;
}

int main(void)
{
	char actual[256];
	char anterior[256] = "";

	while (1) {
		if (leer_evento(actual, sizeof(actual)) == 0) {
			/* "Ninguno" es el texto inicial del modulo: no es un evento */
			if (strcmp(actual, "Ninguno") != 0 &&
			    strcmp(actual, anterior) != 0) {
				printf("Nuevo ejecutable detectado: %s\n", actual);
				fflush(stdout);
				strcpy(anterior, actual);
			}
		}
		sleep(1);                        /* esperar: no usar el 100% del CPU */
	}
	return 0;
}