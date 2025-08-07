
#include "param.h"
#include "memlayout.h"
#include "petersonlock.h"
#include "riscv.h"
#include "proc.h"
#include "defs.h"
#include "petersonlock.h"

#define NUM_PETERSON_LOCKS 15
struct petersonlock peterson_locks[NUM_PETERSON_LOCKS];


// Peterson's lock implementation
// This lock is used to protect the critical section of the code

int
peterson_create(void)
{
  for (int i = 0; i < NUM_PETERSON_LOCKS; i++) {
    if(__sync_lock_test_and_set(&peterson_locks[i].used, 1) == 0){
      __sync_synchronize();  
      peterson_locks[i].used = 1;
      peterson_locks[i].want[0] = 0;
      peterson_locks[i].want[1] = 0;
      peterson_locks[i].turn = 0;
      return i; // this is the lock_id
    }
  }
  return -1; // no free lock available
}

int 
peterson_acquire(int lock_id, int role){
    if (lock_id < 0 || lock_id >= NUM_PETERSON_LOCKS || peterson_locks[lock_id].used == 0 || role < 0 || role > 1) {
        return -1; // invalid lock_id
    }
    struct petersonlock *lock = &peterson_locks[lock_id];
    int other = 1 - role;
    lock->want[role] = 1;
    __sync_synchronize();
    lock->turn = role; 
    __sync_synchronize(); 
    while (lock->want[other] && lock->turn == role){
        yield();
    }
    return 0; // lock acquired

}

int 
peterson_release(int lock_id, int role){
    if (lock_id < 0 || lock_id >= NUM_PETERSON_LOCKS || peterson_locks[lock_id].used == 0 || role < 0 || role > 1) {
        return -1; // invalid lock_id
    }
    struct petersonlock *lock = &peterson_locks[lock_id];
    lock->want[role] = 0;
    __sync_synchronize();
    return 0; // lock released
}

int 
peterson_destroy(int lock_id){
    if (lock_id < 0 || lock_id >= NUM_PETERSON_LOCKS || peterson_locks[lock_id].used == 0) {
        return -1; // invalid lock_id
    }
    struct petersonlock *lock = &peterson_locks[lock_id];
    lock->used = 0;
    return 0; // lock destroyed
}