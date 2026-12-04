#include <linux/init.h> //Se encarga de que funcion es el punto de entrada y de salida del modulo __init y __exit module_init y module_exit
#include <linux/module.h> //Se encarga del licenciamiento del modulo
#include <linux/kernel.h> //Se encarga de que se pueda usar la funcion printk
#include <linux/proc_fs.h> //Se encarga de que funcion proc_create 
#include <linux/string.h> //Se encarga del manejo de cadenas y memoria

static ssize_t lectura_proc (struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
    char *msg = "Hola curso sistemas operativos 2 estamos en el proc\n";
    return simple_read_from_buffer(buf, count, ppos, msg, strlen(msg));

}

static const struct proc_ops proc_fops = {
    .proc_read = lectura_proc,
};


static int __init hola_init(void)
{
    proc_create("archiread", 0444, NULL, &proc_fops);
    pr_info("AVISO: AHORA PUEDES LEER /PROC/ARCHIREAD\n");
    
    return 0;
}


static void __exit adios_exit(void)
{
    remove_proc_entry("archiread", NULL);
    pr_info("Adios ya no mas lectura\n");
}

module_init(hola_init);
module_exit(adios_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("SOPES2");
MODULE_DESCRIPTION("Ejemplo de un modulo de kernel");
MODULE_VERSION("1.0");