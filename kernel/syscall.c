#include "syscall.h"
#include "printk.h"
#include "proc.h"
#include "trap.h"
#include "uart.h"

static uint32_t
get_syscall_arg_raw(int n)
{
    struct proc *p = get_active_process();
    switch (n) {
        case 0: return p->trapframe.a0;
        case 1: return p->trapframe.a1;
        case 2: return p->trapframe.a2;
        case 3: return p->trapframe.a3;
        case 4: return p->trapframe.a4;
        case 5: return p->trapframe.a5;
    }

    panic("Requested invalid argument for syscall");
    return -1;
}

static uint32_t
sys_puts(void)
{
    // TODO handle pointer into process memory appropriately
    //      once virtual memory is used
    char *str = (char *) get_syscall_arg_raw(0);
    uart_puts(str);
    return 0;
}

static uint32_t
sys_getpid(void)
{
    struct proc *p = get_active_process();
    return p->pid;
}

static uint32_t
sys_sleep(void)
{
    register_sleep((void *) &tick_counter);
    sleep();
    return 0;
}

static uint32_t (*syscalls[])(void) = {
    [SYS_PUTS]      = sys_puts,
    [SYS_GETPID]    = sys_getpid,
    [SYS_SLEEP]     = sys_sleep,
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
        uart_putc(' ');
        uart_puts(p->name);
        uart_putc(' ');
        uart_puts("Unknown syscall a7=");
        printint(syscall_number, 10, 0);
        uart_puts("\n");

        p->trapframe.a0 = -1;
    }

}
