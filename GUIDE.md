# OpenMP Programming Guide

OpenMP (Open Multi-Processing) is an API that supports multi-platform shared-memory parallel programming in C, C++, and Fortran. It consists of a set of compiler directives, library routines, and environment variables.

## 1. Environment Setup

### Compilation

To compile a program with OpenMP support using GCC, you need the `-fopenmp` flag.

```bash
gcc -fopenmp -o my_program my_program.c
```

### Execution

You can control the number of threads OpenMP uses by setting the `OMP_NUM_THREADS` environment variable.

```bash
export OMP_NUM_THREADS=4
./my_program
```

## 2. Parallel Regions

The fundamental construct in OpenMP is the parallel region.

```c
#pragma omp parallel
{
    // Code here is executed by all threads
}
```

When a thread encounters this directive, it creates a team of threads. The original thread becomes the master thread (thread ID 0).

## 3. Work sharing Constructs

Work sharing constructs distribute the execution of code among the members of the team.

### Parallel For

Distributes loop iterations among threads.

```c
#pragma omp parallel for
for (int i = 0; i < N; i++) {
    // ...
}
```

### Sections

Allows different threads to execute different sections of code.

```c
#pragma omp parallel sections
{
    #pragma omp section
    {
        // One task
    }
    #pragma omp section
    {
        // Another task
    }
}
```

## 4. Data Environment

Managing data visibility is crucial in parallel programming.

- **`shared(x)`**: All threads access the same memory location for `x`. (Default for most variables declared outside the parallel region).
- **`private(x)`**: Each thread has its own uninitialized local copy of `x`.
- **`firstprivate(x)`**: Same as private, but initialized with the value of `x` from the master thread.
- **`reduction(op:x)`**: Combines local copies of `x` into a global value using operator `op` (e.g., `+:sum`).

## 5. Synchronization

- **`#pragma omp barrier`**: All threads must reach this point before any can proceed.
- **`#pragma omp critical`**: Only one thread can execute this block at a time. Useful for updating shared variables.
- **`#pragma omp atomic`**: Lightweight form of critical, ensures specific memory update is atomic.

---

See the accompanying `.c` files for runnable examples of these concepts.
