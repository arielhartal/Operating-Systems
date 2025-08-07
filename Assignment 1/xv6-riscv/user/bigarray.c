#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define SIZE (1 << 16)  // Total elements = 65536
#define WORKERS 4       // Number of child processes

int *numbers;

int
main(void)
{
  int kids[WORKERS];
  int results[64];
  int i, start, stop, partial;
  int completed;
  long long final = 0;

  numbers = malloc(SIZE * sizeof(int));
  if (!numbers) {
    exit(1, "malloc failed");
  }

  // Fill array with values 0 to SIZE-1
  for (i = 0; i < SIZE; i++) {
    numbers[i] = i;
  }

  printf("Spawning %d children...\n", WORKERS);

  int rc = forkn(WORKERS, kids);
  if (rc < 0) {
    exit(1, "forkn failure");
  }

  if (rc == 0) {
    // Parent code
    printf("Child PIDs: ");
    for (i = 0; i < WORKERS; i++) {
      printf("%d ", kids[i]);
    }
    printf("\n");

    if (waitall(&completed, results) < 0) {
      exit(1, "waitall failure");
    }

    if (completed != WORKERS) {
      printf("Expected %d children, got %d\n", WORKERS, completed);
      exit(1, "incomplete child count");
    }

    for (i = 0; i < completed; i++) {
      int seg = i + 1;
      int size = SIZE / WORKERS;
      int from = (seg - 1) * size;
      int to = (seg == WORKERS) ? SIZE : seg * size;

      printf("Child %d (PID %d) summed [%d-%d] = %d\n",
             seg, kids[i], from, to - 1, results[i]);

      final += results[i];
    }

    printf("Final total: %d\n", (int)final);

    if (final == 2147450880) {
      exit(0, "Sum OK");
    } else {
      exit(1, "Sum mismatch");
    }
  }

  // Child logic
  int id = rc;
  int slice = SIZE / WORKERS;
  start = (id - 1) * slice;
  stop = (id == WORKERS) ? SIZE : id * slice;

  partial = 0;
  for (i = start; i < stop; i++) {
    partial += numbers[i];
  }

  exit(partial, "");
}