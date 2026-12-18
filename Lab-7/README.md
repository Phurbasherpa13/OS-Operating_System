# Lab-7: Sample OS Process Control Block (PCB) Table Using C Structures
## Overview
When a program runs, the operating system creates a process and manages it using a data structure called the Process Control Block (PCB). The PCB stores important information about a process, such as its Process ID (PID), state, Program Counter (PC), CPU registers, and CPU burst time.

In this practical, a C structure is used to represent a PCB. An array of these structures is then created to simulate an OS process table containing three processes.

## Learning Outcomes
- Understand how structures are defined and used in C.
- Represent process information using a Process Control Block (PCB).
- Store multiple PCBs in an array.
- Display process details using a loop.
- Understand the basic relationship between a PCB and the OS process
table

## Commands
    # Compile the source code
    gcc lab1.c -o lab1

    # Run the executable in the background
    ./lab1 

## Evidence 
![alt text](image.png)
The output shows that the process table stores and displays information about multiple processes.The compiler adds **padding bytes** after the char variable to maintain proper **memory alignment** for int variables. During **context switching**, the OS saves the current process's **Program Counter** and **CPU register values** in its `PCB` and restores them when the process runs again.

When `PID 101` requests an I/O operation, its state changes from `Running (X)` to `Waiting (W)`, and after completing I/O, it moves to `Ready (R)`. The program uses a **one-dimensional array** of PCB structures, struct PCB process_table[3];, where each element represents and stores the information of one process.

## Conclusion
This practical demonstrates how C structures and arrays can be used to
represent a simple operating system process table. It helps explain how
a PCB stores process information and how the operating system can use
that information to manage processes


# Author 
- Phurba Sherpa