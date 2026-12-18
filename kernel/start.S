.section .text.init
    .globl  _start
_start:
    mv      tp, a0                      # get hart ID from SBI in a0
    la      sp, __stack_top

    # by convention keep 0 in sscratch while kernel code runs
    # signaling sp is trustworthy kernel stack pointer
    csrw    sscratch, zero

    la      t0, __bss_start
    la      t1, __bss_end
1:
    bgeu    t0, t1, 2f
    sw      zero, 0(t0)
    addi    t0, t0, 4
    j       1b
2:
    call    set_up_handler
    call    main

3:  j       3b

set_up_handler:
    la      t0, trap_entry              # address of trap handler
    csrw    stvec, t0                   # writes t0 into CSR mtvec
    ret

