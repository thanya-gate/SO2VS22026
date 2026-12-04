# Máquina virtual

## Instalaciones necesarias para trabajar en la VM

1. Actualizar sistema
   ```bash
   sudo apt update && sudo apt upgrade -y
   ```

2. Herramientas básicas para compilar C y git para el manejo del repositorio
   ```bash
   sudo apt install build-essential make gcc git -y
   ```

3. Cabeceras del Kernel de Linux, necesarias para la compilación de módulos del kernel
   ```bash
   sudo apt install linux-headers-$(uname -r) -y
   ```
   
4. Para la compilación del Kernel y herramientas para el manejo de json en C y para funciones criptográficas (Serviran más adelante para trabajar con el proyecto)
   ```bash
   sudo apt install libjson-c-dev libssl-dev -y
   sudo apt -y install build-essential libncurses-dev bison flex libssl-dev libelf-dev
   ```

5. (Opcional) Para el uso de SSH si se les hace mucho más cómodo trabajar desde su máquina host.
   ```bash
   sudo apt install openssh-server -y
   ```

   5.1 Configurar SSH en la VM
   ```bash
   sudo systemctl enable ssh
   sudo systemctl start ssh
   ```

   5.2 Para obtener la IP
   ```bash
   ip a
   ```
6. En VSCODE desde nuestra máquina local (No olvidar instalar la extensión en VSCODE "Remote-SSH")
   ```bash
   ssh user@IP
   ```