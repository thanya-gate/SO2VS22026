#include <linux/kernel.h> //
#include <linux/syscalls.h>
#include <linux/mm.h>
#include <linux/vmstat.h>
#include <linux/sysinfo.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/swap.h>

struct ram_info {
    unsigned long total;
    unsigned long used;
    unsigned long free;
    unsigned long cache;
    unsigned int mem_unit;
};

struct swap_info {
    unsigned long total;
    unsigned long used;
    unsigned long free;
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



SYSCALL_DEFINE1(get_swap_info, struct swap_info __user *, ubuf) {
    struct sysinfo info;
    unsigned long swap;
    struct swap_info sinfo;

    si_swapinfo(&info); 
    swap = info.totalswap - info.freeswap; 

    unsigned int mem_unit = info.mem_unit ? info.mem_unit : PAGE_SIZE;

    sinfo.total = info.totalswap;
    sinfo.used = swap;
    sinfo.free = info.freeswap ;
    sinfo.mem_unit = mem_unit;
    
    if (copy_to_user(ubuf, &sinfo, sizeof(sinfo))) {
        return -EFAULT;
    }

    printk(KERN_INFO "get_swap_info: total=%lu, used=%lu, free=%lu\n",
           sinfo.total, sinfo.used, sinfo.free);
    return 0;
}