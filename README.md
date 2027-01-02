# Amao

> ამაოება ამაოებათა [...] ყოველივე ამაო.
>
> Vanity of vanities [...] all is vanity.
>
> - Ecclesiastes 12:8

Amao (ამაო, Georgian for "in vain") is a hobby OS for x86_64, built around a small capability based microkernel.

## Status

Very early. It boots, prints and handles its own faults.

- [X] Physical frame allocator
- [X] Exceptions with register dumps
- [X] Own page tables, read-only code, no-execute data
- [X] Kernel stacks with guard pages
- [X] Slab allocator
- [ ] Threads and scheduler
- [ ] Multiple processors
- [ ] Userspace and IPC
