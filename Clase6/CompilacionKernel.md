# Compilación e instalación del Kernel Linux

## 1. Instalar dependencias

Instalamos las herramientas y bibliotecas necesarias para compilar el kernel.

```bash
sudo apt install build-essential libncurses-dev bison flex libssl-dev libelf-dev fakeroot dwarves
```

## 2. Descargar y descomprimir el kernel

Descargamos la versión 6.12.41 desde el sitio oficial de Linux.

```bash
wget https://www.kernel.org/pub/linux/kernel/v6.x/linux-6.12.41.tar.xz
```

Descomprimimos el código fuente:

```bash
tar -xf linux-6.12.41.tar.xz
```

## 3. Configurar el kernel

Ingresamos al directorio del código fuente:

```bash
cd linux-6.12.41
```

Copiamos la configuración del kernel actualmente instalado:

```bash
cp -v /boot/config-$(uname -r) .config
```

Optimizamos la configuración para incluir principalmente los módulos actualmente cargados:

```bash
make localmodconfig
```

Deshabilitamos las opciones de certificados adicionales y establecemos sus valores como cadenas vacías:

```bash
scripts/config --disable SYSTEM_TRUSTED_KEYS
scripts/config --disable SYSTEM_REVOCATION_KEYS
scripts/config --set-str CONFIG_SYSTEM_TRUSTED_KEYS ""
scripts/config --set-str CONFIG_SYSTEM_REVOCATION_KEYS ""
```

## 4. Compilar el kernel

Iniciamos la compilación utilizando los recursos disponibles del procesador:

```bash
fakeroot make -j$(nproc)
```

Comprobamos si la compilación terminó correctamente:

```bash
echo $?
```

Un resultado `0` indica que el comando terminó correctamente.

## 5. Instalar el kernel

Instalamos los módulos compilados:

```bash
sudo make modules_install
```

Instalamos la imagen del kernel:

```bash
sudo make install
```

## 6. Seleccionar el kernel desde GRUB

Reiniciamos la máquina virtual:

```bash
sudo reboot
```

Durante el arranque, presionamos repetidamente ESC o mantenemos presionada la tecla SHIFT, según la configuración que tenga tu máquina virtual.

En el menú GRUB:

1. Seleccionamos **Advanced options for "Distro usada"**.
2. Buscamos la versión del kernel que acabamos de compilar.
3. Seleccionamos el kernel nuevo y presionamos Enter.

## 7. Comprobar la instalación

Una vez iniciado Linux, comprobamos la versión del kernel activo:

```bash
uname -r
```

Si aparece `6.12.41`, significa que estamos utilizando el kernel compilado.

También podemos verificar los módulos instalados:

```bash
ls /lib/modules/
```