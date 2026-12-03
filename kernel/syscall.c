#include "syscall.h"
#include "printk.h"
#include "proc.h"
#include "uart.h"

static uint32_t
sys_puts(void)
{
    // NEXT: TODO process arguments
    puts("puts() syscall\n");
}

static uint32_t (*syscalls[])(void) = {
    [SYS_PUTS]      = sys_puts,
};

void
syscall(void)
{
    struct proc *p = get_active_process();
    uint32_t syscall_number = p->trapframe.a7;

    if (
        syscall_number > 0
        && syscall_number < (sizeof(syscalls) / sizeof(syscalls[0]))
        && syscalls[syscall_number]
    ) {
        p->trapframe.a0 = syscalls[syscall_number]();
    } else {
        printint(p->pid, 10, 0);
        putc(' ');
        puts(p->name);
        putc(' ');
        puts("Unknown syscall a7=");
        printint(syscall_number, 10, 0);
        puts("\n");

        p->trapframe.a0 = -1;
    }

}
