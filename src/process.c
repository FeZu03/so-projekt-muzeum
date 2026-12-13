#include "process.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

pid_t spawn_process(const char *path, const char *name, const char *arg)
{

    sigset_t block;
    sigset_t old;

    if (sigemptyset(&block) == -1)
    {
        perror("sigemptyset");
        exit(1);
    }

    if (sigaddset(&block,SIGUSR1) == -1)
    {
        perror("sigaddset");
        exit(1);
    }

    if (sigaddset(&block,SIGTERM) == -1)
    {
        perror("sigaddset");
        exit(1);
    }


    if (sigprocmask(SIG_BLOCK,&block,&old) == -1)
    {
        perror("sigprocmask");
        exit(1);
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        execl(path, name, arg, NULL);
        perror("execl");
        exit(1);
    }

    if(sigprocmask(SIG_SETMASK,&old,NULL) == -1)
    {
        perror("sigprocmask");
        exit(1);
    }

    return pid;
}