#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <dirent.h>

/* Demonstrates: fork(), exec(), getpid(), opendir(), readdir() */

void demo_fork_exec() {
    pid_t pid;
    printf("\n--- fork() and exec() Demo ---\n");

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        /* Child process */
        printf("Child PID  : %d\n", getpid());
        printf("Parent PID : %d\n", getppid());
        printf("Child executing 'ls -la' via execl():\n\n");
        execl("/bin/ls", "ls", "-la", ".", NULL);
        /* If exec fails */
        perror("execl failed");
        exit(1);
    } else {
        /* Parent process */
        printf("Parent PID : %d\n", getpid());
        printf("Forked child with PID: %d\n", pid);
        wait(NULL); /* Wait for child to finish */
        printf("\nChild process finished.\n");
    }
}

void demo_opendir_readdir(const char *path) {
    DIR *dir;
    struct dirent *entry;

    printf("\n--- opendir() / readdir() Demo ---\n");
    printf("Listing directory: %s\n\n", path);

    dir = opendir(path);
    if (dir == NULL) {
        perror("opendir failed");
        return;
    }

    printf("%-20s %s\n", "Name", "Type");
    printf("-------------------------------\n");
    while ((entry = readdir(dir)) != NULL) {
        const char *type = (entry->d_type == DT_DIR) ? "[DIR]" : "[FILE]";
        printf("%-20s %s\n", entry->d_name, type);
    }

    closedir(dir);
    printf("\nDirectory closed.\n");
}

int main() {
    printf("========================================\n");
    printf("       System Calls Demonstration\n");
    printf("========================================\n");
    printf("Current Process PID: %d\n", getpid());

    demo_fork_exec();
    demo_opendir_readdir(".");

    return 0;
}
