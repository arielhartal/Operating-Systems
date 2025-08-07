# Assignment 3 - Shared Memory and Inter-Process Communication

This assignment focuses on implementing shared memory mechanisms and inter-process communication (IPC) in xv6.

## Overview
This assignment explores advanced memory management concepts by implementing shared memory pages between processes and developing efficient inter-process communication mechanisms using lock-free data structures.

## Tasks Implemented

### Task 1: Shared Memory System Calls
- **Files**: 
  - `kernel/proc.c` - Core shared memory implementation
  - `kernel/sysproc.c` - System call wrappers
  - `user/shmem_test.c` - Shared memory testing program
- **Description**: Implementation of shared memory functionality between processes
- **Key Features**:
  - `map_shared_pages(src_pid, dst_pid, src_va, size)` - Map pages from source to destination process
  - `unmap_shared_pages(addr, size)` - Unmap shared pages
  - `get_parent_pid()` - Retrieve parent process ID
  - Memory sharing between parent and child processes
  - Proper memory management and cleanup

### Task 2: Inter-Process Communication via Shared Memory
- **Files**: 
  - `user/log_test.c` - Advanced IPC testing with circular buffer
  - Shared memory implementation from Task 1
- **Description**: Implementation of lock-free circular buffer for IPC using shared memory
- **Key Features**:
  - Lock-free circular buffer implementation
  - Atomic compare-and-swap operations
  - Message passing between multiple processes
  - Producer-consumer pattern implementation
  - Memory alignment and data structure management

## Algorithm Details

### Shared Memory Implementation
- **Memory Mapping**: Direct page sharing between process address spaces
- **Reference Counting**: Proper tracking of shared pages
- **Copy-on-Write**: Efficient memory sharing with write protection
- **Process Lookup**: Efficient process location by PID

### Lock-Free Circular Buffer
- **Atomic Operations**: Using compare-and-swap for thread-safe operations
- **Memory Ordering**: Proper memory barriers for consistency
- **Producer-Consumer**: Multiple writers, single reader pattern
- **Message Format**: Structured message headers with length and sender ID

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

### Test Shared Memory
```bash
$ shmem_test
=== Shared Memory Test Begins ===
Process memory size after allocation: [size] bytes
Parent: Writing data to shared memory...
Child: Reading shared data...
Parent: Data verification successful
Child: Data matches expected values
Shared memory test completed successfully
```

### Test Inter-Process Communication
```bash
$ log_test
=== IPC Log Test Begins ===
Creating shared circular buffer...
Spawning child processes...
Child 0: Sending 20 messages
Child 1: Sending 10 messages
Parent: Receiving messages...
Message 0 from Child 0: "Message 0 from process 0"
Message 1 from Child 1: "Message 0 from process 1"
[Additional messages...]
IPC test completed - all messages received
```

## Key Files Modified

### Kernel Files
- `kernel/proc.c` - Added shared memory functions:
  - `map_shared_pages()` - Map pages between processes
  - `unmap_shared_pages()` - Unmap shared pages
  - `locate_process()` - Find process by PID
- `kernel/sysproc.c` - System call implementations
- `kernel/syscall.c` - Added system call numbers
- `kernel/defs.h` - Function declarations

### User Files
- `user/shmem_test.c` - Shared memory testing and validation
- `user/log_test.c` - Advanced IPC with circular buffer
- `user/user.h` - Added system call declarations
- `user/usys.pl` - Added system call entries

## Key Concepts Demonstrated

### Memory Management
- **Shared Memory**: Efficient memory sharing between processes
- **Virtual Memory**: Page-level memory management
- **Memory Protection**: Proper access control and cleanup
- **Reference Counting**: Tracking shared resource usage

### Inter-Process Communication
- **Lock-Free Programming**: Atomic operations for synchronization
- **Circular Buffers**: Efficient bounded queues
- **Message Passing**: Structured communication protocols
- **Producer-Consumer**: Multiple writers, single reader patterns

### Performance Considerations
- **Zero-Copy**: Direct memory sharing without copying
- **Atomic Operations**: Hardware-supported synchronization
- **Memory Alignment**: Efficient memory access patterns
- **Cache Efficiency**: Minimizing cache line conflicts

## Learning Outcomes
- Understanding advanced memory management concepts
- Implementation of shared memory mechanisms
- Lock-free programming and atomic operations
- Inter-process communication design patterns
- Performance optimization in system programming
- Memory safety and resource management

## Assignment Requirements
See `os252-assignment3.pdf` for detailed assignment requirements and grading criteria.

## Troubleshooting
- Ensure proper memory alignment for atomic operations
- Verify correct process PID handling
- Check for memory leaks in shared page management
- Monitor system performance under high IPC load
- Validate message ordering in concurrent scenarios
