# Assignment 2 - Synchronization and Peterson Locks

This assignment focuses on implementing synchronization primitives, specifically Peterson locks and tournament-based synchronization algorithms in xv6.

## Overview
This assignment explores concurrent programming and synchronization mechanisms by implementing Peterson locks and a tournament tree algorithm for mutual exclusion.

## Tasks Implemented

### Task 1: Peterson Lock Implementation
- **Files**: 
  - `kernel/petersonlock.c`, `kernel/petersonlock.h` - Core Peterson lock implementation
  - `user/test_peterson.c` - Test program for Peterson locks
- **Description**: Implementation of Peterson's algorithm for mutual exclusion between two processes
- **Key Features**:
  - `peterson_create()` - Create a new Peterson lock
  - `peterson_acquire(lock_id, role)` - Acquire lock with specified role (0 or 1)
  - `peterson_release(lock_id, role)` - Release lock
  - `peterson_destroy(lock_id)` - Destroy Peterson lock
  - Supports multiple concurrent Peterson locks

### Task 2: Tournament Tree Synchronization
- **Files**: 
  - `user/libtournament.c` - Tournament algorithm library implementation
  - `user/tournament.c` - Test program demonstrating tournament usage
- **Description**: Implementation of tournament tree algorithm for N-process mutual exclusion
- **Key Features**:
  - `tournament_create(processes)` - Create tournament structure for N processes
  - `tournament_acquire()` - Acquire exclusive access using tournament algorithm
  - `tournament_release()` - Release exclusive access
  - Scalable synchronization for multiple processes
  - Built on top of Peterson locks

## Algorithm Details

### Peterson Lock Algorithm
Peterson's algorithm provides mutual exclusion for exactly two processes using shared memory:
- Uses two flags and one turn variable
- Guarantees mutual exclusion, progress, and bounded waiting
- Lock-free algorithm (no kernel synchronization primitives needed)

### Tournament Algorithm  
Tournament tree algorithm extends two-process mutual exclusion to N processes:
- Organizes processes in a binary tree structure
- Each internal node represents a Peterson lock
- Processes compete in tournament-style elimination
- Winner of tournament gets exclusive access
- Provides fairness and scalability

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

### Test Peterson Lock
```bash
$ test_peterson
Testing Peterson lock with 2 processes...
Process 0: Acquired lock
Process 0: In critical section
Process 0: Released lock
Process 1: Acquired lock
Process 1: In critical section
Process 1: Released lock
Peterson lock test completed successfully
```

### Test Tournament Algorithm
```bash
$ tournament 4
Creating tournament for 4 processes...
Process 0: Entering tournament
Process 1: Entering tournament  
Process 2: Entering tournament
Process 3: Entering tournament
Process X: Won tournament - in critical section
Process X: Exiting critical section
[Additional processes continue...]
Tournament test completed
```

## Key Files Modified

### Kernel Files
- `kernel/petersonlock.c` - Peterson lock implementation
- `kernel/petersonlock.h` - Peterson lock header
- `kernel/syscall.c` - Added Peterson lock system calls
- `kernel/syscall.h` - System call number definitions
- `kernel/sysproc.c` - Peterson lock system call wrappers

### User Files
- `user/test_peterson.c` - Peterson lock testing program
- `user/libtournament.c` - Tournament algorithm library
- `user/tournament.c` - Tournament testing program
- `user/user.h` - Added Peterson lock function declarations
- `user/usys.pl` - Added Peterson lock system call entries

## Key Concepts Demonstrated

### Synchronization Primitives
- Lock-free mutual exclusion algorithms
- Memory barriers and atomic operations
- Process synchronization without kernel support

### Scalability
- Two-process algorithm (Peterson) → N-process algorithm (Tournament)
- Tree-based hierarchical synchronization
- Performance analysis with varying process counts

### Correctness Properties
- **Mutual Exclusion**: Only one process in critical section
- **Progress**: If processes want to enter, one will succeed
- **Bounded Waiting**: Waiting time is bounded
- **Fairness**: All processes eventually get access

## Performance Considerations
- Tournament algorithm: O(log N) time complexity per process
- Memory usage: O(N) Peterson locks for N processes
- Scalability: Efficient for moderate numbers of processes
- Cache performance: Considers memory locality

## Learning Outcomes
- Understanding classic synchronization algorithms
- Implementation of lock-free mutual exclusion
- Hierarchical synchronization design patterns
- Performance analysis of concurrent algorithms
- Integration of user-space and kernel-space synchronization

## Assignment Requirements
See `os252-assignment2.pdf` for detailed assignment requirements and grading criteria.

## Troubleshooting
- Ensure proper memory barriers for Peterson locks
- Verify correct role assignment in tournament tree
- Check for race conditions in lock acquire/release
- Monitor system performance under high contention
