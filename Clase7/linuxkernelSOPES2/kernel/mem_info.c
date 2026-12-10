#include <linux/kernel.h> //
#include <linux/syscalls.h>
#include <linux/mm.h>
#include <linux/vmstat.h>
#include <linux/sysinfo.h>
#include <linux/uaccess.h>
#include <linux/string.h>

struct ram_info {
    unsigned long total;
    unsigned long used;
    unsigned long free;
    unsigned long cache;
    unsigned int mem_unit;
};

SYSCALL_DEFINE1(get_ram_info, struct ram_info __user *,ubuf) {
    struct sysinfo info;
    unsigned long cached_pages, cached, used;
    struct ram_info rinfo;

    si_meminfo(&info);
    cached_pages = global_node_page_state(NR_FILE_PAGES)-info.bufferram;
    cached = cached_pages * PAGE_SIZE;

    unsigned int mem_unit=info.mem_unit?info.mem_unit:PAGE_SIZE;
    used = (info.totalram - info.freeram - info.bufferram - cached/mem_unit) * mem_unit;


    rinfo.total = info.totalram * mem_unit;
    rinfo.used = used;
    rinfo.free = info.freeram * mem_unit;
    rinfo.cache = cached;
    rinfo.mem_unit = mem_unit;

    if (copy_to_user(ubuf, &rinfo, sizeof(rinfo)))
        return -EFAULT;

    printk(KERN_INFO "Total RAM: %lu\n  Utilizada: %lu\n  Libre: %lu\n  Cache: %lu", rinfo.total, rinfo.used, rinfo.free, rinfo.cache);
    return 0;
}