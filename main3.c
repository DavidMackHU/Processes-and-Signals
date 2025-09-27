#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // fork, getpid, getppid, sleep
#include <sys/types.h>  // pid_t
#include <sys/wait.h>   // wait
#include <time.h>       // time

void child_process();

int main() {
    pid_t pid;
    int i;

    // Create two children
    for (i = 0; i < 2; i++) {
        pid = fork();
        if (pid == 0) {
            // Child
            child_process();
        } else if (pid < 0) {
            perror("Fork failed");
            exit(1);
        }
    }

    // Parent waits for both children
    for (i = 0; i < 2; i++) {
        int status;
        pid_t completed_pid = wait(&status);
        if (WIFEXITED(status)) {
            printf("Child Pid: %d has completed with exit status: %d\n",
                   completed_pid, WEXITSTATUS(status));
        }
    }

    return 0;
}

void child_process() {
    pid_t pid = getpid();
    pid_t parent_pid = getppid();

    // Unique random seed
    srandom(time(NULL) ^ (pid << 16));

    int n = 1 + (random() % 30);  // loop count (≤30)

    for (int i = 0; i < n; i++) {
        int t = 1 + (random() % 10);  // sleep time (≤10)
        printf("Child Pid: %d is going to sleep for %d seconds!\n", pid, t);
        sleep(t);
        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n",
               pid, parent_pid);
    }

    exit(0);
}
