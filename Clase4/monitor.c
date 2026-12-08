#include <linux/init.h> //macros __init y __exit para identificar las funciones de inicialización y finalización del módulo
#include <linux/module.h> //definiciones para crear módulos del kernel y declarar sus metadatos
#include <linux/kernel.h>//funciones y macros generales del kernel, como pr_info() y pr_err()
#include <linux/moduleparam.h>//permite definir parámetros configurables al cargar el módulo
#include <linux/proc_fs.h>//permite crear y eliminar entradas dentro del sistema de archivos virtual /proc
#include <linux/fs.h>//define estructuras y operaciones relacionadas con archivos
#include <linux/kprobes.h>//proporciona la infraestructura Kprobe para instrumentar funciones del kernel
#include <linux/binfmts.h> //define linux_binprm, estructura utilizada durante la preparación de ejecutables
#include <linux/dcache.h> //proporciona funciones para trabajar con rutas y estructuras del sistema de archivos
#include <linux/string.h> //funciones para manipulación y comparación de cadenas
#include <linux/spinlock.h> //proporciona mecanismos de sincronización mediante spinlocks
#include <linux/sched.h> //definiciones relacionadas con tareas y planificación del kernel

//PARA DEFINIR LA RUTA A VIGILAR
static char *directorio = NULL; //se declara un puntero (cadena) para el directorio a vigilar
module_param(directorio, charp, 0444); //se declara un parametro de modulo llamado directorio

//PARA DEFINIR LA ENTRADA EN /PROC
static struct proc_dir_entry *entrada_proc; //declaración de un puntero a struct proc_dir_entry llamado entrada_proc

//PARA DEFINIR EL KPROBE
static struct kprobe kp; //para el almacenamiento de nuestra config del punto a observar

//PARA MENSAJES EN EL PROC
//static const char *mensaje = "Estoy en el /proc\n"; //mensaje para imprimir en proc
static char last_executed[256] = "Ninguno\n"; //para almacenar el ultimo ejecutable que se ejecuto en el directorio vigilado

//PARA EL SPINLOCK: se necesita para poder acceder a secciones criticas, en este caso el acceso a la variable last_executed
//que se estara modificando en handler_pre y leyendo en leer_proc, por lo que se necesita un spinlock para evitar condiciones de carrera
static DEFINE_SPINLOCK(lock); //se declara un spinlock llamado last_executed_lock


//funcion para la observacion, el kprobe la llama cuando la ejecucion lega al punto que se esta observando (security_bprm_check)
static int handler_pre(struct kprobe *p, struct pt_regs *regs) {
    struct linux_binprm *bprm = (struct linux_binprm *)regs->di; //obtiene un puntero llamado bprm, que es el primer argumento de la funcion security_bprm_check
    unsigned long flags; //almacena el estado de las interrupciones para restaurarlo
    char buf[200]; //buf para dpath construya la ruta del ejecutable
    char *path; //pntero de la ruta obtenida

    //si no hay archivo ejecutable, se imprime un mensaje y se retorna 0
    if(!bprm ||!bprm->file)
    {
        pr_info("No hay archivo ejecutable\n"); 
        return 0;
    }

    //se obtiene la ruta del archivo ejecutable y se almacena en path
    path = d_path(&bprm->file->f_path, buf, sizeof(buf)); 

    //si path es un puntero a error, se retorna 0
	if (IS_ERR(path))
		return 0;

    if(strncmp(path, directorio, strlen(directorio)) != 0) //si el valor de path es igual al valor de directorio
    {
        //pr_info("Ejecutable fuera del directorio vigilado: %s\n", path); //se imprime el valor de path
        return 0; 
    }
       //return 0; 
    pr_info("Ejecutando: %s\n", path); //se imprime el valor de path


    spin_lock_irqsave(&lock, flags); //empieza a proteger la seccion critica last_executed
    snprintf(last_executed, sizeof(last_executed), "%s\n", path); //se copia el valor de path en last_executed
    spin_unlock_irqrestore(&lock, flags); //se libera la seccion critica last_executed

    return 0;
}

//funcion para leer el archivo proc
static ssize_t leer_proc(struct file *file, char __user *buf, size_t count, loff_t *ppos) //se declara una funcion llamada leer_proc que recibe un puntero a struct file llamado file, un puntero a char llamado buf, un size_t llamado count y un loff_t llamado ppos
{
    char tmp[256]; 
    unsigned long flags;

    spin_lock_irqsave(&lock, flags);//empieza a proteger la lectura
    strscpy(tmp, last_executed, sizeof(tmp)); //se copia el contenido al bufer local
    spin_unlock_irqrestore(&lock, flags); //se libera

    //copia el contenido del bufer local al bufer de usuario, y retorna la cantidad de bytes copiados
    return simple_read_from_buffer(buf, count, ppos, tmp, strlen(tmp)); 
}

//tabla de instrccioenes de proc, se le asigna la funcion leer_proc a la operacion proc_read
//'cada que detectes esta accion ejecuta mi funcion'
static const struct proc_ops proc_file_ops = {
    .proc_read = leer_proc, 
};

static int __init hola_init(void)
{
    int re; //pra tomar el registro de kprobes

    entrada_proc = proc_create("antivirus", 0444, NULL, &proc_file_ops); //creacion del archivo proc
    //si la variable entrada_proc es NULL
    if (!entrada_proc) 
    {
        pr_err("Error al crear la entrada en /proc\n"); 
        return -ENOMEM; //se retorna un error de memoria
    }
    pr_info("Modulo Cargado \n");
    pr_info("Vigilando Directorio: %s\n", directorio); //se imprime el valor del parametro de modulo directorio
    kp.symbol_name = "security_bprm_check"; //se asigna el nombre de la funcion a vigilar
    kp.pre_handler = handler_pre; //llama al handler_pre cuando se llega al punto de observacion
    re = register_kprobe(&kp); //registra el punto de observaci[on]
    if (re < 0) //si no hay registro se borra proc
    {
        pr_err("Error al registrar el kprobe: %d\n", re); 
        proc_remove(entrada_proc); 
        return -1;
    }

    return 0;
}


static void __exit adios_exit(void)
{
    unregister_kprobe(&kp); //se desregistra el kprobe con la funcion unregister_kprobe
    proc_remove(entrada_proc); //se elimina la entrada en /proc
    pr_info("Adios curso sistemas operaticos 2\n");
}

module_init(hola_init);
module_exit(adios_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("SOPES2");
MODULE_DESCRIPTION("Ejemplo de un modulo de kernel");
MODULE_VERSION("1.0");