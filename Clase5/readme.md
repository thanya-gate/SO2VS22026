# Daemon

1. Compilar el daemon
   ```bash
   make
   ```

2. Ejecutarlo
   ```bash
    sudo ./daemon
   ```

3. Verificar los logs
   ```bash
   tail -f /tmp/daemon.log
   cat /tmp/daemon.log
   ```

4. Terminar el daemon
   ```bash
   pgrep -af ./daemon
   sudo kill -SIGTERM PID
   ```
