// Mutual exclusion lock.
#ifndef PETERSONLOCK_H
#define PETERSONLOCK_H
#include "types.h"
#include "spinlock.h"

struct petersonlock {
  uint used;       // Is the lock held?
  uint turn;        // The turn variable for Peterson's algorithm.
  int want[2];    // Want to enter critical section?

};

#endif