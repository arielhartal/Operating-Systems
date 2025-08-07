# Operating Systems Course - xv6 Assignments

This repository contains coursework assignments for Operating Systems course (OS 252), implementing various features and concepts in the xv6 operating system.

## Course Overview

xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix Version 6 (v6), implemented for modern RISC-V multiprocessor using ANSI C. Through these assignments, we explore fundamental operating system concepts including system calls, synchronization primitives, and memory management.

## Assignments

### [Assignment 1](./Assignment%201/) - System Calls and Process Management
- **Tasks**: Basic system calls implementation and process management
- **Key Features**:
  - Hello World and Goodbye programs
  - Memory size system call (`memsize`)
  - Memory management testing
  - Big array allocation handling

### [Assignment 2](./Assignment%202/) - Synchronization and Locks
- **Tasks**: Peterson locks and tournament-based synchronization
- **Key Features**:
  - Peterson lock implementation
  - Tournament tree synchronization algorithm
  - Lock testing and validation
  - Multi-process synchronization

### [Assignment 3](./Assignment%203/) - Shared Memory and IPC
- **Tasks**: Shared memory implementation and inter-process communication
- **Key Features**:
  - Shared memory pages between processes
  - Memory mapping and unmapping system calls
  - Process communication through shared buffers
  - Lock-free circular buffer implementation
  - Parent PID retrieval system call

## Getting Started

### Prerequisites
- Docker (for devcontainer support)
- VS Code with Remote Containers extension
- RISC-V toolchain (included in devcontainer)

### Installation
1. Clone this repository:
   ```bash
   git clone https://github.com/arielhartal/Operating-Systems.git
   cd Operating-Systems
   ```

2. For each assignment, navigate to the respective directory and follow the specific instructions in the assignment's README.

### Running with DevContainer (Recommended)
1. Open VS Code and select `File -> Open Folder`
2. Select the assignment folder (e.g., `Assignment 1/xv6-riscv/`)
3. Press "Reopen in Container" when prompted
4. Build and run xv6:
   ```bash
   make qemu
   ```

## Repository Structure
```
├── Assignment 1/           # System calls and process management
│   ├── os252-assignment1.pdf
│   └── xv6-riscv/         # Modified xv6 source code
├── Assignment 2/           # Synchronization and locks
│   ├── os252-assignment2.pdf
│   └── xv6-riscv/         # Modified xv6 source code
├── Assignment 3/           # Advanced OS concepts
│   ├── os252-assignment3.pdf
│   └── xv6-riscv/         # Modified xv6 source code
└── README.md              # This file
```

## Key Learning Outcomes
- Understanding system call implementation
- Process and memory management
- Synchronization primitives and their applications
- Lock-free and lock-based algorithms
- Operating system kernel development

## Resources
- [xv6 Book](https://pdos.csail.mit.edu/6.1810/2023/xv6/book-riscv-rev3.pdf)
- [MIT 6.1810 Course](https://pdos.csail.mit.edu/6.1810/)
- [RISC-V Specification](https://riscv.org/specifications/)

## License
The xv6 code is licensed under the MIT license. See individual LICENSE files in each assignment directory.

## Acknowledgments
This coursework is based on the xv6 operating system developed by MIT's PDOS group. Special thanks to the xv6 development team and the course instructors.
