# Lab 2 - Investigating Process Lifecycles and OS Interaction

## Overview 
In the directory, we will be understanding how OS keeps track of PIDs and PPIDs, also exit codes and its importance, standard input (stdin) and standard output (stdout) stream for OS to read/write output and input respectively, and lastly conditional branching based on user input and exit codes.

## Learning Objectives
1. Demonstrate how OS keeps track of PIDs and PPIDS.
2. Analyze about exit codes and its importance.
3. Map the gap between high level C program and low level OS process management.

# Task 1: The Long Running Process
## Concept 
In this lab, we'll understand the concept of PID and practically demonstrate how OS keeps track of process ID and look how it can be seen while process is actually running in the background.

## Commands
    # Compile the source code
    gcc task1_alive.c -o task1

    # Run the executable in the background
    ./task1 &

    # Monitor the process for PID
    ps aux | grep 'task1'

## Evidence
-
# Task 2: Process Identity (PID & PPID)
## Concept
When we talk about linux system, each process is assigned with PID as we have already seen in the above task, but there also exist parent process ID (PPID) which is the process that created the child process (in most cases PPID is our shell)

`PPID : It is a ID for process which created a child process.`

## Commands
    # Compile the source code
    gcc task2_identity.c -o task2

    # Run the program in the background
    ./task2 &

    # Verify it
    ps -p [PID] -o pid,ppid,command
    

# Task 3: Exit Codes and OS Feedbacks
When a program finishes executing, it returns an integer value called an exit status (or return code) to the Operating System (OS) through the main() function.
- return 0; means the program executed successfully.
- return 1; or any other non-zero value means an error or failure occurred.

**Why is this important?**
The OS uses the return value to understand whether the program completed successfully or encountered an error. Other programs can also use this value to decide whether to continue or stop execution.

## Commands 
    # Compile the source code
    gcc task3_exit.c -o task3

    # Run the program
    ./task3

    # Verify it
    echo $?

# Task 4: Standard I/O Streams

## Concept
This task demonstrates that the Operating System (OS) provides two main data streams, stdin and stdout. These streams act as communication channels that allow programs to receive input and display output.

- stdin: An input stream that allows a program to receive and read data.
- stdout: An output stream that allows a program to send and display data.

# Commands
```bash
    # Compile the source code
    gcc task4_input.c -o task4

    # Run the program
    ./task4
```

# Task 5: Conditional Execution and Termination
## Concept
This task demonstrates that a program can follow different execution paths depending on user input and return different exit codes. This is important in automated scripts and pipelines, where the exit code of a previous operation determines whether the process should continue or stop.

### Commands
```bash
# Compile the source code
gcc task5_control.c -o task5

# Run the program
./task5

# Verify it
echo $? 
```

# Author 
- Phurba Sherpa
