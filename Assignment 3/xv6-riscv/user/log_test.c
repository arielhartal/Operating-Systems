#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define NCHILD 10
#define BUFFER_SIZE 4096
#define MAX_MESSAGE_LEN 100

struct message_header {
    uint16 length;
    uint16 sender;
};

static inline uint32
atomic_compare_and_swap(volatile uint32 *ptr, uint32 expected, uint32 new_val) {
    return __sync_val_compare_and_swap(ptr, expected, new_val);
}

static inline uint64
align4(uint64 addr) {
    return (addr + 3) & ~3;
}

void
int_to_str(int num, char *out) {
    if (num == 0) {
        out[0] = '0';
        out[1] = '\0';
        return;
    }

    int len = 0;
    int temp = num;
    while (temp > 0) {
        len++;
        temp /= 10;
    }

    out[len] = '\0';
    while (num > 0) {
        out[--len] = '0' + (num % 10);
        num /= 10;
    }
}

void
child_process(uint64 shared, int cid, uint64 size) {
    int num_messages = (cid == 0) ? 20 : 10;

    for (int i = 0; i < num_messages; i++) {
        char msg[MAX_MESSAGE_LEN];
        char num_buf[12];
        char cid_buf[12];

        char *p = msg;
        strcpy(p, "Message ");
        p += strlen("Message ");
        int_to_str(i, num_buf);
        strcpy(p, num_buf);
        p += strlen(num_buf);
        strcpy(p, " from child ");
        p += strlen(" from child ");
        int_to_str(cid, cid_buf);
        strcpy(p, cid_buf); // msg leng is 22/23 in this format

        //p += strlen(cid_buf); // for adding text for msg
        //strcpy(p, " says hi");

        int total_len = strlen(msg);
        uint64 curr = shared;
        int tries = 0;

        while (curr + sizeof(struct message_header) + total_len < shared + size && tries < 1000) {
            curr = align4(curr);
            if (curr + sizeof(struct message_header) + total_len >= shared + size)
                break;

            volatile uint32 *hdr = (volatile uint32 *)curr;
            uint32 expected = 0;
            struct message_header temp = { total_len, cid };
            uint32 encoded = *(uint32 *)&temp;

            if (atomic_compare_and_swap(hdr, expected, encoded) == 0) {
                char *payload = (char *)(curr + sizeof(struct message_header));
                memcpy(payload, msg, total_len);
                break;
            } else {
                struct message_header *existing = (struct message_header *)hdr;
                curr += sizeof(struct message_header) + existing->length;
                curr = align4(curr);
                tries++;
            }
        }

        sleep(1);
    }

    exit(0);
}

void
parent_process(uint64 shared, uint64 size) {
    int total = 0;
    int rounds = 0;

    while (rounds < 30) {
        uint64 ptr = shared;
        int new_data = 0;

        while (ptr + sizeof(struct message_header) < shared + size) {
            ptr = align4(ptr);
            if (ptr + sizeof(struct message_header) >= shared + size)
                break;

            volatile uint32 *hdr_ptr = (volatile uint32 *)ptr;
            uint32 val = *hdr_ptr;

            if (val == 0) {
                ptr += sizeof(struct message_header);
                continue;
            }

            struct message_header *hdr = (struct message_header *)&val;
            if (hdr->length == 0 || hdr->length > MAX_MESSAGE_LEN || hdr->sender >= NCHILD) {
                ptr += sizeof(struct message_header);
                continue;
            }

            if (ptr + sizeof(struct message_header) + hdr->length >= shared + size)
                break;

            char content[MAX_MESSAGE_LEN + 1];
            memcpy(content, (char *)(ptr + sizeof(struct message_header)), hdr->length);
            content[hdr->length] = '\0';

            printf("Parent got from child %d (len=%d): %s\n", hdr->sender, hdr->length, content);
            *hdr_ptr = 0;

            ptr += sizeof(struct message_header) + hdr->length;
            total++;
            new_data = 1;
        }

        if (new_data)
            rounds = 0;
        else
            rounds++;

        sleep(1);
    }

    printf("Parent: Total messages received = %d\n", total);

    for (int i = 0; i < NCHILD; i++)
        wait(0);

    printf("Parent: All children done\n");
}

int
main(void) {
    printf("=== Concurrent Logger ===\n");

    char *shared_buf = sbrk(BUFFER_SIZE);
    if (shared_buf == (char *)-1) {
        printf("Failed to allocate shared buffer\n");
        exit(1);
    }

    memset(shared_buf, 0, BUFFER_SIZE);
    printf("Shared memory at %p (%d bytes)\n", shared_buf, BUFFER_SIZE);

    for (int i = 0; i < NCHILD; i++) {
        int pid = fork();
        if (pid < 0) {
            printf("Fork failed for child %d\n", i);
            exit(1);
        }

        if (pid == 0) {
            uint64 mapped = map_shared_pages(get_parent_pid(), getpid(), shared_buf, BUFFER_SIZE);
            if (mapped == -1) {
                printf("Child %d: Failed to map memory\n", i);
                exit(1);
            }

            child_process(mapped, i, BUFFER_SIZE);
        }
    }

    parent_process((uint64)shared_buf, BUFFER_SIZE);
    exit(0);
}
