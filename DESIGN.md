# Karesansui Design Documentation

## Process Handling

Karesansui follows the same model as xv6 and Linux in that each process has its own kernel stack in addition to the user stack.

### Invariants

- A process running in user mode has an empty kernel stack

