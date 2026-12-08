#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <errno.h>

pid_t spawn_process(const char *path, const char *name)
{
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        execl(path, name, NULL);
        perror("execl");
        exit(1);
    }

    return pid;
}

int main(void)
{
    pid_t pid = spawn_process("./bin/cashier", "cashier");
    pid_t pid2 = spawn_process("./bin/technician", "technician");

    printf("[dyrektor] PID: %d | kasjer: %d | technik: %d\n", getpid(), pid, pid2);

    int status;

    for (;;) {
        pid_t finished_pid = wait(&status);

        if (finished_pid == -1) {
            if (errno == ECHILD) {
                printf("[dyrektor] wszystkie dzieci zakonczyly prace\n");
                break;
            }
            else {
                perror("wait");
                exit(1);
            }
        }
        else {
            if (WIFEXITED(status)) {
                printf("[dyrektor] dziecko: %d zakonczylo sie ze statusem: %d\n", finished_pid, WEXITSTATUS(status));
            }
            else {
                if(WIFSIGNALED(status)) {
                    printf("[dyrektor] dziecko: %d zostalo zabite przez sygnal o numerze: %d \n",finished_pid,WTERMSIG(status));
                }
            }
        }
    }

    return 0;
}