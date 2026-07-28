OPERATING SYSTEMS COURSEWORK - OS TASKS

Directory Structure:

OS_task/
├── README.txt
├── task1_threading/
│   └── task1.c
├── task2_memory/
│   └── task2.c
├── task3_filesystem/
│   └── task3.c
└── task4_network/
    ├── server.c
    └── client.c

Prerequisites:

- OS: Linux / Ubuntu / WSL
- Compiler: gcc
- Libraries: pthread (built-in POSIX threads)

Install build tools (if not installed):
  sudo apt update && sudo apt install build-essential tree -y


COMPILATION AND EXECUTION INSTRUCTIONS


TASK 1: Process Management & Multi-threading

Description: Demonstrates multi-threaded execution with mutex 
             synchronization, deadlock prevention via lock ordering, 
             and Round-Robin CPU scheduling simulation.

Compilation Command:
  cd ~/OS_task/task1_threading
  gcc -Wall task1.c -o task1 -lpthread

Execution Command:
  ./task1


TASK 2: Memory Management Simulation

Description: Simulates virtual memory paging and compares FIFO and 
             LRU page replacement algorithms with hit/miss ratio logic.

Compilation Command:
  cd ~/OS_task/task2_memory
  gcc -Wall task2.c -o task2

Execution Command:
  ./task2


TASK 3: Secure File System Operations

Description: Implements user authentication, Unix permission verification 
             (r/w/x for owner/group/others), XOR encryption/decryption, 
             and security audit logging.

Compilation Command:
  cd ~/OS_task/task3_filesystem
  gcc -Wall task3.c -o task3

Execution Command:
  ./task3

View Security Audit Log:
  cat audit.log


TASK 4: Network Programming & IPC (Client-Server Sockets)

Description: Multi-threaded TCP/IP socket protocol supporting AUTH, 
             ECHO commands, error handling, and parallel client connections.

Note: Requires two terminal windows/tabs running simultaneously.

Terminal 1 (Server):
  cd ~/OS_task/task4_network
  gcc -Wall server.c -o server -lpthread
  ./server

Terminal 2 (Client):
  cd ~/OS_task/task4_network
  gcc -Wall client.c -o client
  ./client


QUICK COMMANDS

Compile and Run Tasks 1 to 3 sequentially (Single command line):
  gcc -Wall ~/OS_task/task1_threading/task1.c -o ~/OS_task/task1_threading/task1 -lpthread && ~/OS_task/task1_threading/task1 && gcc -Wall ~/OS_task/task2_memory/task2.c -o ~/OS_task/task2_memory/task2 && ~/OS_task/task2_memory/task2 && gcc -Wall ~/OS_task/task3_filesystem/task3.c -o ~/OS_task/task3_filesystem/task3 && ~/OS_task/task3_filesystem/task3

Clean up compiled binaries and log files:
  rm -f ~/OS_task/task1_threading/task1 ~/OS_task/task2_memory/task2 ~/OS_task/task3_filesystem/task3 ~/OS_task/task3_filesystem/audit.log ~/OS_task/task3_filesystem/sensitive_data.txt ~/OS_task/task4_network/server ~/OS_task/task4_network/client
