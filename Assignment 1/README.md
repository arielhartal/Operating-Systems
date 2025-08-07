# Assignment 1 - System Calls and Process Management

This assignment focuses on implementing basic system calls and understanding process management in xv6.

## Overview
In this assignment, we implement fundamental system calls and explore memory management concepts in the xv6 operating system.

## Tasks Implemented

### Task 1: Hello World and Goodbye Programs
- **Files**: `user/helloworld.c`, `user/goodbye.c`
- **Description**: Basic user programs demonstrating system call usage
- **Learning Goals**: Understanding user-space programs and system call interface

### Task 2: Memory Size System Call
- **Files**: 
  - `user/memsize_test.c` - Test program for memory size functionality
  - Modified system call infrastructure in kernel
- **Description**: Implementation of `memsize()` system call that returns the current memory usage
- **Key Features**:
  - Returns current memory allocation in bytes
  - Tracks memory allocation and deallocation
  - Integration with xv6's memory management system

### Task 3: Big Array Management
- **Files**: `user/bigarray.c`
- **Description**: Testing memory allocation with large arrays
- **Learning Goals**: Understanding memory limits and allocation strategies

## Building and Running

### Prerequisites
- RISC-V toolchain
- QEMU for RISC-V
- Docker (for devcontainer)

### Quick Start with DevContainer
1. Open the `xv6-riscv` folder in VS Code
2. Click "Reopen in Container" when prompted
3. Build and run:
   ```bash
   make qemu
   ```

### Manual Build
```bash
cd xv6-riscv
make
make qemu
```

## Testing the Implementation

### Test Hello World
```bash
$ helloworld
Hello World!
```

### Test Goodbye
```bash
$ goodbye
Goodbye!
```

### Test Memory Size
```bash
$ memsize_test
Initial memory size: [size] bytes
After allocation: [size] bytes
After free: [size] bytes
```

### Test Big Array
```bash
$ bigarray
[Tests large memory allocation]
```

## Key Files Modified
- `user/helloworld.c` - Hello world program
- `user/goodbye.c` - Goodbye program  
- `user/memsize_test.c` - Memory size testing program
- `user/bigarray.c` - Big array allocation testing
- `user/user.h` - Added memsize system call declaration
- `user/usys.pl` - Added memsize system call entry
- Kernel files for memsize system call implementation

## Learning Outcomes
- Understanding the user-kernel interface
- System call implementation from user space to kernel space
- Memory management and tracking in operating systems
- Process creation and execution in xv6

## Assignment Requirements
See `os252-assignment1.pdf` for detailed assignment requirements and grading criteria.

## Troubleshooting
- If QEMU doesn't start, ensure RISC-V toolchain is properly installed
- For devcontainer issues, ensure Docker is running and VS Code has Remote Containers extension
- Check that all modified files are properly integrated into the Makefile
