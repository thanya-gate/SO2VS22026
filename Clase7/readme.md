# Agregar e instalar una syscall personalizada en Linux

## 1. Crear la syscall

Dentro del código fuente del kernel, ubicamos la carpeta kernel/ y creamos o modificamos el archivo .c donde implementaremos nuestra syscall.

Aquí escribimos la función que realizará la operación desde el espacio de kernel.

## 2. Agregar la syscall al Makefile

Dentro de la carpeta kernel/, modificamos el archivo Makefile para incluir el archivo .o correspondiente a nuestra implementación.

obj-y     = mem_info.o

Esto permite que nuestro archivo forme parte del proceso de compilación del kernel.

## 3. Registrar la syscall en la tabla

Abrimos el archivo:

```bash
arch/x86/entry/syscalls/syscall_64.tbl
```

Agregamos nuestra syscall siguiendo la estructura de las demás entradas:

```text
NUMERO  common  NOMBRE_SYSCALL  sys_NOMBRE_SYSCALL
548	common	get_ram_info		sys_get_ram_info
```

- NUMERO: número asignado a nuestra syscall.
- common: indica que está disponible para las interfaces de 64 y 32 bits compatibles con esta entrada.
- NOMBRE_SYSCALL: nombre de la syscall.
- sys_NOMBRE_SYSCALL: nombre de la función implementada en el kernel.

Debemos utilizar un número disponible y comprobar que no esté asignado a otra syscall.

## 4. Compilar el kernel

Desde la carpeta principal del código fuente del kernel, iniciamos la compilación utilizando los recursos disponibles del procesador:

```bash
fakeroot make -j$(nproc)
```

Comprobamos si la compilación terminó correctamente:

```bash
echo $?
```

Un resultado 0 indica que el comando terminó correctamente.

## 5. Instalar el kernel

Instalamos los módulos compilados:

```bash
sudo make modules_install
```

Instalamos la imagen del kernel:

```bash
sudo make install
```

## 6. Reiniciar el sistema

Reiniciamos el equipo 

```bash
sudo reboot
```

Y ya podremos usar nuestro programa en modo usuario donde estemos llamando a la syscall con su respectivo identificador.