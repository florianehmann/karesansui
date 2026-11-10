# Karesansui Design Documentation

## Invariants

### Process Handling

| ID            | Where                                                          | `sp` / Stack                                          | `MIE`                  | `MPIE`                                    | `mepc`                                    | `hart_state.proc` |
| ------------- | -------------------------------------------------------------- | ----------------------------------------------------- | ---------------------- | ----------------------------------------- | ----------------------------------------- | ----------------- |
| INV-PROC-0001 | process code, e.g., loop in `dummy_a`                          | stack of the active process                           | 1                      | x                                         | x                                         | active process    |
| INV-PROC-0002 | trap entry (before first instruction in assembly in `start.S`) | stack of the active process                           | `MIE` <- 0             | `MPIE` <- `MIE`                           | `mepc` = interrupted PC                   | active process    |
| INV-PROC-0003 | `trap_handler`                                                 | stack of the active process, below the saved frame    | 0                      | valid until overwritten by other trap     | valid until overwritten by other trap     | active process    |
| INV-PROC-0004 | after `yield()`, in `scheduler`                                | boot stack (`__stack_top`, where `main` runs)         | 0, inherited from trap | from previously trapped process           | from previously trapped process           | 0                 |
| INV-PROC-0005 | scheduler `swtch`es into resumed process                       | stack of the active process, inside its old `yield()` | 0                      | must be that which belongs to the process | must be that which belongs to the process | active process    |

