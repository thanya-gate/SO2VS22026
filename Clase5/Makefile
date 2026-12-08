CC = gcc
CFLAGS = -Wall -I/usr/include/cjson
LIBS = -lssl -lcrypto -lcjson

all: daemon

daemon: daemon.c
	$(CC) $(CFLAGS) daemon.c -o daemon $(LIBS)

clean:
	rm -f daemon