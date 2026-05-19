#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

#define SHM_SIZE 1024

int main() {
    key_t key;
    int shmid;
    char *shm_ptr;

    /* Generate unique key */
    key = ftok(".", 'S');
    if (key == -1) { perror("ftok"); exit(1); }

    /* Create shared memory segment */
    shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) { perror("shmget"); exit(1); }

    printf("===== IPC Using Shared Memory =====\n");
    printf("Shared Memory ID: %d\n", shmid);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        /* ---- CHILD: Reader ---- */
        sleep(1); /* Wait for parent to write */

        shm_ptr = (char *)shmat(shmid, NULL, 0);
        if (shm_ptr == (char *)-1) { perror("shmat (child)"); exit(1); }

        printf("\n[Child  PID=%d] Reading from shared memory:\n", getpid());
        printf("Message: \"%s\"\n", shm_ptr);

        shmdt(shm_ptr);
        exit(0);

    } else {
        /* ---- PARENT: Writer ---- */
        shm_ptr = (char *)shmat(shmid, NULL, 0);
        if (shm_ptr == (char *)-1) { perror("shmat (parent)"); exit(1); }

        const char *msg = "Hello from Parent via Shared Memory!";
        strncpy(shm_ptr, msg, SHM_SIZE);

        printf("\n[Parent PID=%d] Written to shared memory:\n", getpid());
        printf("Message: \"%s\"\n", shm_ptr);

        wait(NULL); /* Wait for child */
        shmdt(shm_ptr);

        /* Destroy shared memory */
        shmctl(shmid, IPC_RMID, NULL);
        printf("\n[Parent] Shared memory removed.\n");
    }

    return 0;
}
