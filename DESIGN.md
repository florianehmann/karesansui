# Karesansui Design Documentation

## Process Handling

Karesansui follows the same model as xv6 and Linux in that each process has its own kernel stack in addition to the user stack.
Like in xv6, each process has a trapframe in memory that holds the registers of a user process at the time a trap occurs.

### Invariants

- A process running in user mode has an empty kernel stack
- A process running in user mode has a pointer to its trapframe in `mscratch`

