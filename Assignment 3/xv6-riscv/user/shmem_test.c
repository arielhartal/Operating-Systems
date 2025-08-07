#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

#define PGSIZE 4096
#define ALLOC_SIZE (PGSIZE + 200)
#define ENABLE_UNMAP 0  // Set to 1 if you want to test unmapping behavior

void report_size(const char *label) {
  printf("Process memory size %s: %d bytes\n", label, (int)(uint64)sbrk(0));
}

int main() {
  char *data_ptr;
  uint64 child_mapping;
  int pid;
  uint64 original_size;

  printf("=== Shared Memory Test Begins ===\n");

  data_ptr = sbrk(ALLOC_SIZE);
  if (data_ptr == (char *)-1) {
    printf("Error: sbrk allocation failed.\n");
    exit(1);
  }

  for (int i = 0; i < ALLOC_SIZE; i++) {
    data_ptr[i] = 'A' + (i % 26);
  }

  printf("Parent allocated %d bytes at address %p\n", ALLOC_SIZE, data_ptr);
  report_size("before fork in parent");

  pid = fork();
  if (pid < 0) {
    printf("Fork failed.\n");
    exit(1);
  }

  if (pid == 0) {
    // === Child process ===
    printf("Child process started (PID %d)\n", getpid());
    report_size("before mapping in child");

    original_size = (uint64)sbrk(0);

    child_mapping = map_shared_pages(get_parent_pid(), getpid(), data_ptr, ALLOC_SIZE);
    if (child_mapping == -1) {
      printf("map_shared_pages failed in child.\n");
      exit(1);
    }

    printf("Child mapped shared memory at address %p\n", (void *)child_mapping);
    report_size("after mapping in child");

    // === Write "Hello daddy" in shared memory ===
    strcpy((char *)child_mapping, "Hello daddy");

    // Also write an end marker at the end
    if (ALLOC_SIZE > 50) {
      char suffix[] = "CHILD_WROTE_END";
      int len = strlen(suffix);
      strcpy((char *)child_mapping + ALLOC_SIZE - len - 1, suffix);
    }

    if (ENABLE_UNMAP) {
      if (unmap_shared_pages((void *)child_mapping, ALLOC_SIZE) != 0) {
        printf("Child failed to unmap pages.\n");
        exit(1);
      }

      report_size("after unmapping in child");

      if ((uint64)sbrk(0) == original_size) {
        printf("Memory size in child returned to original (%d bytes)\n", (int)original_size);
      } else {
        printf("Mismatch: expected %d, got %d bytes\n", (int)original_size, (int)(uint64)sbrk(0));
      }
    }

    char *m = malloc(50);
    if (!m) {
      printf("malloc failed in child\n");
      exit(1);
    }

    strcpy(m, "malloc works");
    printf("Child malloc result: %s\n", m);
    report_size("after malloc in child");
    free(m);

    exit(0);
  }

  // === Parent process ===
  int status;
  wait(&status);

  printf("=== Parent Post-Fork Verification ===\n");

  // === Print the message written by child ===
  printf("Parent reads message: %s\n", data_ptr);

  // Also check end marker
  if (ALLOC_SIZE > 50) {
    char expected_end[] = "CHILD_WROTE_END";
    char actual_end[sizeof(expected_end)];
    int len = strlen(expected_end);
    memcpy(actual_end, data_ptr + ALLOC_SIZE - len - 1, len);
    actual_end[len] = '\0';

    if (strcmp(actual_end, expected_end) == 0) {
      printf("Parent reads end marker: %s\n", actual_end);
    } else {
      printf("Mismatch in end of shared memory. Expected: %s, Got: %s\n", expected_end, actual_end);
    }
  }

  report_size("after child exit in parent");

  printf("\nTo test automatic cleanup behavior, set ENABLE_UNMAP to 0 and rebuild.\n");

  exit(0);
}
