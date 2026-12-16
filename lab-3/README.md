# Lab 3 - Data Types and OS Memory Management

## Overview
In this lab, we understand that different data types has different sizes. The process of allocating the memory space for any type of data. Different segment of virtual memory and what they holds.

## Learning Objectives
- Explain the concept of data types
- Understand the sizes of data types based on system architecture
- Differentiate multiple memory segment and their uses

## Task A: Data Type Size Exploration
Different data types has to be allocated with different sizes. The process of allocating memory space for each data type happens in the following way:

1. Compiler identify the data type and space required for that type and request OS for the space on stack
2. OS finds the free space in the stack and reserves that memory address to store variable data
3. Since we have memory address reserved, now any type of data can be stored at that address

Following is the table representing data type size across different system architecture:
![data type sizes](./images/lab-1.png)

We have created a program `size.c` to verify the data type sizes in 64 bit architecture (as my device is 64 bit). Following is the output of the program:

![size program output](./images/lab-2.png)

>[!Note]
> **Question**: Why `sizeof(long)` differ between 32-bit and 64-bit architecture? <br><br>
> **Answer**: Size of any data type is based on architecture's data model. **`ILP32`** data model is used in 32-bit system where registers, addresses, and word size are 32 bits, so *long* is always 4 bytes (32 bits), whereas, **`LP64`** data model is used in most 64-bit linux machine where normally registers and addresses are 64-bit so *long* is always 8 bytes (64 bits)


## Task B: Memory Segment Address Mapping
As we know that when a program is ran, it becomes process and OS sets up private virtual address space just for that process. The address space has 5 different segments i.e. stack, heap, bss, data, and text. Each of them holding different data.

To understand this concept we created a program `segments.c` where we initialized different variable to verify its memory addresses and to determine in which segment does each variable falls.


**Hierarchy of Memory Segment**
* Highest Memory Address: **`0x16ced2498`** (Stack)
* Lowest Memory Address: **`0x102f34000`** (Data)

Let's calculate the address different between the stack address and heap address: 

* Stack address in decimal: 6,122,448,024
* Heap address in decimal: 4,353,023,824
* Difference: 1,769,424,200 bytes (~1.65 GB)


## Author
**Student name**: Phurba Sherpa <br>
**Module**: Programming & Operating System


