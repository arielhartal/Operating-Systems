#include "user.h"
#include "kernel/types.h"





int
main(int argc, char *argv[])
{


  if (argc < 2) {
    printf("Usage: tournament <num_processes>\n");
    exit(1);
  }

  int n = atoi(argv[1]);
  int index = tournament_create(n);


  if (index < 0){
    exit(1);
  }
  
    
    int acquire = tournament_acquire();

    if (acquire < 0) {
      printf("Process %d failed to acquire lock\n", index);
      exit(1);
    }


    // Critical section
    
    printf("Process %d (PID %d) ENTER critical section \n", index, getpid());
    
    int release = tournament_release();
    
    if (release < 0) {
      printf("Process %d failed to release lock\n", index);
      exit(1);
    }
  
  exit(0);
}
