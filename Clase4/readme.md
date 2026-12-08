# monitor.c
Este módulo del kernel permite monitorear la ejecución de programas dentro de un directorio específico mediante el uso de Kprobes. Intercepta la función security_bprm_check() para obtener la ruta del ejecutable, comprobar si pertenece al directorio vigilado y almacenar la ruta del último programa detectado. Finalmente, permite consultar esta información desde el espacio de usuario mediante una entrada en /proc/antivirus.

1. Compilar el módulo del kernel
   ```bash
   make
   ```

2. Cargar el módulo en el kernel con el directorio a vigilar
   ```bash
    sudo insmod monitor.ko directorio=/home/thani/prueba
   ```

3. Ejecutar un programa en tu directorio

4. Verificar los mensajes del kernel
   ```bash
   sudo dmesg | tail
   ```

5. Consultar el último ejecutable detectado
   ```bash
   cat /proc/antivirus
   ```

6. Descargar el módulo del kernel
   ```bash
    sudo rmmod monitor
   ```