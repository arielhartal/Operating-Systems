#include "kernel/types.h"
#include "user/user.h"

int main() {
    printf("Initial memory size: %d bytes\n", memsize());

    char *p = malloc(20000);  // allocate 20k
    if (p == 0) {
        printf("malloc failed\n");
        exit(1, "");
    }

    printf("After allocation: %d bytes\n", memsize());

    free(p);

    printf("After free: %d bytes\n", memsize());

    exit(0, "");
}