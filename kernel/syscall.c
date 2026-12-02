#include "syscall.h"
#include "printk.h"
#include "proc.h"
#include "uart.h"

void
syscall(void)
{
    struct proc *p = get_active_process();
    puts("Syscall handler: a7=");
    printint(p->trapframe.a7, 16, 0);
    puts("\n");
}
