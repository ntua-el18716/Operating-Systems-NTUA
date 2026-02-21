# Operating Systems - NTUA

Lab Exercises

## Lab 1 - Report 1

This lab was focused on:

- Getting familiar with the Linux environment and basic filesystem/tooling.
- Compiling C code into object files and linking them into executables (Makefiles).
- Working with the lab’s starter programs (build/run/debug workflow).

## Lab 2 - Report 2

This lab was focused on:

- Using system calls for low-level file I/O (`open`, `read`, `write`, `close`).
- Process creation and control with `fork()` / `wait()` and observing parent–child behavior.
- Parallelizing a task using multiple processes and communicating results using IPC (pipes) and signals.

## Lab 3 - Report 3

This lab was focused on:

- Synchronization and race conditions: locks (mutex) vs atomic operations.
- Implementing and comparing synchronization strategies under contention.
- Parallel Mandelbrot computation using threads, and observing performance/scaling as the thread count increases.

## Lab 4 - Report 4

This lab was focused on:

- Virtual memory concepts through experimentation: address space layout and mappings.
- Using `mmap()` for private/shared mappings, memory-mapped files, and page permissions (`mprotect`).
- Observing copy-on-write behavior after `fork()` and how physical pages change after writes.
- Parallel Mandelbrot computation using **processes** with shared memory (either synchronized output or buffered output printed by the parent).

Some files (e.g., helper libraries like `mandel-lib` and other support code) were provided by the course staff, and some are not included in this repository.
