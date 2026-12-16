# Lab 3.2 - Mapping Process Runtime Topography

## Overview
In this lab, we will explore three additional memory segments: .bss, heap, and stack. We will examine the memory boundaries between static and dynamic allocations. Using runtime debugging techniques, we will inspect memory maps, identify storage regions, and analyze the hexadecimal values stored in memory.

### Technical Assessment Question
- **Q1**: Prove mathematically that both stack and heap segment moves towards each other during process expansion cycle.

- **Q2**: If two same program are executed from two different terminal windows, will they share the same address location? Explain this in terms of virtual memory spaces and operating system process isolation.

## Learning Objectives
- Assess the physical memory boundaries between static and dynamic segment of memory

- Learn hardware debugging techniques with GNU debugger (GDB)

## Task A: Building with Debugging Symbols
![alt text](image.png)

We have compiled the source code into executable with additional `-g` flag which is used to preserve the symbols and it will be easier to navigate throughout our program in debugger.

### Command
```bash
# compile it with preservation flag
gcc -g demo.c -o demo
```
## Task B: Setting Boundaries and Runtime Positioning
![alt text](image-1.png)
We set the breakpoint at **line 20** while the heap allocation and local registers are active. Notice that all three different variables from different memory segments have been assigned with following memory addresses:
- **BSS**: `0xaaaac6840014`
- **Stack**: `0xffffeb2f12ac`
- **Heap**: `0xaaaadac1f010`

### Task C: Mapping Static BSS Segment Bounds
![alt text](image-2.png)

We used `info files` to query structural mapping arrangement and we can see that *.bss* memory segment range from `0xaaaac6840010` to `0xaaaac6840018`
- **starting address**: `0xaaaac6840010`
- **ending address**: `0xaaaac6840018`
 ![alt text](image-3.png)
 Mathematically, our global uninitialized variable at memory address `0xaaaac6840014` falls inside .bss segment.

### Task D: Reading Program Header
![alt text](image-4.png)
![bss address and info files](./images/lab-6.png)
| Item | Value |
|-----------|----------|
|`.bss` start |`0x0000000000020010` |
|`.bss` end | `0x0000000000020018` |
| `&bss_global_var` | `0x20014` |

![alt text](image-5.png)
- **readelf -l**: This shows the program header. These tells the OS loader how to load the file into memory. It basically tells which chunks to map where, and with what permissions (R/W/E)

- **info files**: It shows different sections (bss, data, text, rodata, etc) after the program has ran and loaded into the memory. Output are runtime memory ranges.

## Post-Lab Technical Assessment Questions

### Prove mathematically that both stack and heap segment moves towards each other during process expansion cycle.

| Region | Start Address | End Address | Address Printed By Program |
|----------|----------|----------|----------|
| [Stack] | `0x0000fffffc33e000` | `0x0000fffffc35f000` | `0xfffffc35da4c` |
| [Heap] | `0x0000aaaada69a000` | `0x0000aaaada800000` | `0xaaaada69a010` |

`0x0000aaaada800000` < `0x0000fffffc33e000`, so this mean that heap sits at lower address and the stack at higher address. Between them is the unused vitual address space.

- The heap grows **upward** when `malloc` requires more memory.

- The stack grows **downward** when each function call pushes new frame.

### If two same program are executed from two different terminal windows, will they share the same address location? Explain this in terms of virtual memory spaces and operating system process isolation.

Two running programs will most likely have different virtual memory addresses. Even if both programs have identical virtual addresses, they will still use different physical memory locations because each process has its own virtual address space.

**Virtual Memory Space**
Each process has its own private virtual address space. When we print memory addresses using the `%p` format specifier, we are displaying virtual addresses rather than actual physical RAM addresses. This translation is handled by the page table, where each process has its own page table that maps virtual addresses to their corresponding physical memory addresses.

**Process Isolation**
All processes are isolated from one another, meaning that one process cannot directly access or interfere with another process's memory. This is because each process has its own page table, which manages the mapping of virtual addresses to physical memory, preventing unauthorized access to another process's memory.

## Author
**Student name**: Phurba Sherpa