# Lab 3.1 - Auditing of Text and Initialized Data Segments via Hardware Disassembly

## Overview
In this lab, we examine the internal memory layout of a program using the GDB tool. We explore different memory segments and inspect the values stored in each segment.

### Technical Assessment Question
- **Q1**: Does my system executes operation under Little-Endian serialization style or a Big-Endian serialization style? Verify it with GDB

- **Q2**: Why does OS has seperate memory segment for executable machine instruction (.text) and constant read only data (.rodata) if both of them are read only?

## Learning Objective
- Identify the different memory segments and understand their respective functions.
- Determine the boundaries between the text segment (.text, .rodata) and the initialized data segment (.data).
- Examine and analyze the data stored in different memory segments.

## Task A: Building with Debugging Symbols
![alt text](image.png)
When compiling a program for debugging and inspecting its runtime behaviour, we use the -g flag with GCC. This flag includes debugging information in the compiled file, allowing GDB to display function names, variable names, and source code line numbers during inspection.

Following command is used for compilation: `gcc -g demo2.c -o demo2`

## Task B: Setting Breakpoint and Runtime Positioning 
We set the break point at line 21 to halt the operation right before the execution of that particular line we kept the break point.
![alt text](image-1.png)

**Architecture** : Notice the path for libthread_db library `aarch64-linux-gnu`, which basically mean its 64-bit ARM running this binary environment.
![alt text](image-2.png)

**Data Address** : `0xaaaaaaac0010` is the runtime pointer address for the initialized global variable in our program.
![alt text](image-3.png)

**Which is lower** : Have a look at the pointer address for both data segment (`0xaaaab0e10010`) and text code segment (`0xaaaab0df07e8`), and it is clear that **text code** block sits lower in the address layout

**Why GDB halted at line 22, when break point was specified as line 21** : It happens because line 21 is just the comment, there's no instruction to stop at so gdb moves the break point to the next line with actual instruction.

## Task C: Mapping Static Text and Data Section Bounds
We use `info files` in the gdb to display details about program's binary file and where its different section are loaded into the memory.
![alt text](image-4.png)

In the above image, **`elf64-littlearch64`** where 64 means 64-bit addresses (8-byte pointers), little means little endian byte order, and aarch64 is the ARM CPU type.

![alt text](image-5.png)

.text segment runs from `0x...06c0` to `0x...087c` and the function `check_execution()` at `0x...7e8` falls inside the data segment.

![alt text](image-6.png)
.rodata runs from `0x...0898` to `0x...0998`. The `text_string_literal` pointer address falls under .rodata because its `0x...8a0`

![alt text](image-7.png)
.data runs from `0x...20000` to `0x...20020`. The global initialized variable at `0x...20010` falls inside. It is only 10 byte past the start.

![alt text](image-8.png)
In the image above, we can notice that .data segment starts at `0x...20000` and ends at `0x...20020` where bss begins at `0x...20020` so it can be concluded that .data segment occupies the lower memory range.

## Task D: Auditing Initialized Data Memory Layouts
First, we use the command print 'data_global_variable' to display the memory address of the initialized global variable 'data_global_variable'. The command returns the address **0xaaaaab220010**, which can also be verified by comparing it with the program's output.

Examining memory and value stored at the memory address of `data_global_variable` with following the command: `x/wx &data_global_variable` yields us the following result:
![alt text](image-9.png)

Secondly, we examine the memory address of `text_string_literal` with the following commands: `print text_string_literal` and `x/s text_string_literal`, and **important thing to note here is**: that we do not have `&` ahead of variable name when examining it. Well, the reason behind it is that the variable itself is already character pointer which holds the address.

![alt text](image-10.png)

As we are working with this executable in little endian ARM machine, we get the following output: `0x78	0x56	0x34	0x12` when we examine the structure of how value is stored in memory with the following command: `x/4xb &data_global_variable`
![alt text](image-11.png)

Above shown output is basically a byte-order where the least significant byte comes first in memory and so on which is exactly opposite of how we have written the value in program.

## Task E: Workspace Demobilization

`continue` command in gdb runs the program until it finishes and `quit` command exits the GDB itself.

## Post-Lab Technical Assessment Questions

### Why does OS isolate .text and .rodata if both are read only?

First, let's understand why the text and read-only data segments are kept separate even though both have read-only permissions. The main difference is their execution permission: the .text segment contains executable code, whereas the .rodata segment stores read-only data that cannot be executed.

| Section | R | W | X |
| --- | --- | --- | --- |
| .text | **yes** | no | **yes** |
| .rodata | **yes** | no | no |
| .data | **yes** | **yes** | no |


If both of them where kept as same segment, the memory page would have applied same permission setting for both of them which means that either .text would have been non-executable (which is not possible) or .rodata would have been executable (and thats not possible either).

## Author
**Student name**: Phurba Sherpa
