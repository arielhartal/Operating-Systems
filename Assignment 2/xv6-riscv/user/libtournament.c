#include "user.h"



struct level_info {
    int lock_index;
    int role;
};

int *tree = 0;        
struct level_info *path = 0;     // per-process
int tournament_id = -1;
int levels = 0;

int 
tournament_create(int processes){
    if ((processes & (processes - 1)) != 0 || processes < 2){
        return -1;
    }

    // Number of locks needed = num_processes - 1
    int num_locks = processes - 1;
    tree = malloc(sizeof(int) * num_locks);

    if (tree == 0) {
        printf("malloc failed");
        exit(1);
    }
    for (int x = processes; x > 1; x >>= 1)
        levels++;

  // For each internal node, reserve a Peterson lock
    for (int i = 0; i < num_locks; i++) {
        int lock_id = peterson_create();
        if (lock_id < 0) {
            printf("peterson_create failed");
            free(tree);
            return -1;
        }
        tree[i] = lock_id;
    }

    
    for (int i = 0; i < processes; i++) {
        int pid = fork();
        if (pid < 0) return -1;
        else if (pid == 0) {
  
            tournament_id = i;

            path = malloc(sizeof(struct level_info) * levels);
            if (!path) exit(1);

            for (int l = levels - 1; l >= 0; l--) {
                int role = (i & (1 << (levels - l - 1))) >> (levels - l - 1);
                int lock_l = i >> (levels - l);
                int lock_index = lock_l + ((1 << l) - 1);

                path[l].lock_index = lock_index;
                path[l].role = role;
            }

            return i;
        }
    }

   
    // Parent process
    for (int i = 0; i < processes; i++) {
        wait(0);
        return -1;
    }
    
    return 0;
}

int 
tournament_acquire(void){
    for(int l = levels - 1 ; l >= 0; l--){ 
        int lock_index = path[l].lock_index;
        int role = path[l].role;
        int lock_id = tree[lock_index];
      
        if (peterson_acquire(lock_id, role) < 0) {
            printf("peterson_acquire failed");
            return -1;
        }
        
    }
    return 0;
}

int
tournament_release(void){
    for (int l = 0; l < levels; l++){ 
        int lock_index = path[l].lock_index;
        int role = path[l].role;
        int lock_id = tree[lock_index];
               
        if (peterson_release(lock_id, role) < 0) {
            printf("peterson_release failed");
            return -1;
        }

        
    }
    return 0;
}