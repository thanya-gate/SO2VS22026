#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/sched/signal.h> //informacion de la adminitracion de procesos y señales

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Thani");
MODULE_DESCRIPTION("Ejemplo de monitor de procesos en el kernel de Linux");

static int __init monitor_init(void) {
    struct task_struct *task;
    int count = 1;
    printk(KERN_INFO "Inicializando monitor de procesos...\n");

    for_each_process(task) {
        if (count < 15) {
            printk(KERN_INFO "Proceso %d: PID=%d, Nombre=%s, Estado=%ld\n", count, task->pid, task->comm, task->__state);
            count++;
        }
    }
    printk(KERN_INFO "Total de procesos monitorizados: %d\n", count );

    
    return 0;
}

static void __exit monitor_exit(void) {
    printk(KERN_INFO "Saliendo del monitor de procesos...\n");
}

module_init(monitor_init);
module_exit(monitor_exit);

