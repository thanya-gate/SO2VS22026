#include <linux/init.h> //Se encarga de que funcion es el punto de entrada y de salida del modulo __init y __exit module_init y module_exit
#include <linux/module.h> //Se encarga del licenciamiento del modulo
#include <linux/kernel.h> //Se encarga de que se pueda usar la funcion printk

static char* mensaje = "Hola clase";
static int contador = 1;

module_param(mensaje, charp, S_IRUGO); 
module_param(contador, int, S_IRUGO);

static int __init hola_init(void)
{
    pr_debug("Modulo cargado: %s, contador: %d\n", mensaje, contador);
    for (int i = 0; i < contador; i++) {
        pr_info("%s\n", mensaje);
    }
    
    return 0;
}


static void __exit adios_exit(void)
{
    pr_info("Adios curso sistemas operaticos 2\n");
}

module_init(hola_init);
module_exit(adios_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("SOPES2");
MODULE_DESCRIPTION("Ejemplo de un modulo de kernel");
MODULE_VERSION("1.0");