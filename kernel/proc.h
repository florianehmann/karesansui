#pragma once

#include <stdint.h>

struct context {
	uint32_t ra;
	uint32_t sp;
	
	uint32_t s0;
	uint32_t s1;
	uint32_t s2;
	uint32_t s3;
	uint32_t s4;
	uint32_t s5;
	uint32_t s6;
	uint32_t s7;
	uint32_t s8;
	uint32_t s9;
	uint32_t s10;
	uint32_t s11;
};

struct trapframe {
    uint32_t kernel_satp;   // unused for now
    uint32_t kernel_sp;     // top of processe's kernel stack
	uint32_t kernel_trap;   // unused for now
	uint32_t user_pc;
    uint32_t kernel_tp;
	uint32_t ra;
	uint32_t sp;
	uint32_t gp;
	uint32_t tp;
	uint32_t t0;
	uint32_t t1;
	uint32_t t2;
	uint32_t s0;
	uint32_t s1;
	uint32_t a0;
	uint32_t a1;
	uint32_t a2;
	uint32_t a3;
	uint32_t a4;
	uint32_t a5;
	uint32_t a6;
	uint32_t a7;
	uint32_t s2;
	uint32_t s3;
	uint32_t s4;
	uint32_t s5;
	uint32_t s6;
	uint32_t s7;
	uint32_t s8;
	uint32_t s9;
	uint32_t s10;
	uint32_t s11;
	uint32_t t3;
	uint32_t t4;
	uint32_t t5;
	uint32_t t6;
};

struct hart {
	struct proc *proc;
	struct context context;
	// Do I need the off stack stuff?
};

extern struct hart hart_state;

enum procstate { UNUSED, USED, RUNNABLE, RUNNING, SLEEPING };

struct proc {
	int                 pid;
    uint32_t            kstack;         // top of kernel stack
    enum procstate      state;
	struct trapframe    trapframe;
	struct context      context;
    void                *sleep_channel;
	char                name[16];
};

void            swtch(struct context *, struct context *);
void            userret(void) __attribute__((noreturn));
struct proc*    get_active_process(void);
void            scheduler(void) __attribute__((noreturn));
void            switch_to_scheduler(void);
void            yield(void);
void            sleep(void);
void            wakeup(void *);
void            register_sleep(void *);
void            forkret(void);
void            setup_dummy_processes(void);
