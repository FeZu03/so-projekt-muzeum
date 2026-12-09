#include "log.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>
#include <fcntl.h>
#include <string.h>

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

    char buf[64];
    snprintf(buf,sizeof(buf),"[dyrektor] PID: %d\n",getpid());
    save_log(buf);

    sigset_t director_set;

    if(sigemptyset(&director_set) == -1)
    {
        perror("sigemptyset");
        exit(1);
    }

    if(sigaddset(&director_set,SIGUSR1) == -1)
    {
        perror("sigaddset");
        exit(1);
    }

    if(sigprocmask(SIG_BLOCK,&director_set,NULL) == -1)
    {
        perror("sigprocmask");
        exit(1);
    }

    pid_t pid = spawn_process("./bin/cashier", "cashier");
    pid_t pid2 = spawn_process("./bin/technician", "technician");

    printf("[dyrektor] PID: %d | kasjer: %d | technik: %d\n", getpid(), pid, pid2);

    if(kill(pid,SIGUSR1) == -1){
        perror("kill");
        exit(1);
    }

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