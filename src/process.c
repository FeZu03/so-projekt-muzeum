#include "process.h"
#include "log.h"
#include <sys/wait.h>
#include <errno.h>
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


void wait_for_children(const char *who)
{
    int status;
    char buf[256];

    for (;;)
    {
        pid_t finished_pid = wait(&status);

        if (finished_pid == -1)
        {
            if (errno == EINTR)
                continue;

            if (errno == ECHILD)
            {
                snprintf(buf, sizeof(buf), "[%s] wszystkie dzieci zakonczyly prace\n", who);
                save_log(buf);
                break;
            }

            perror("wait");
            exit(1);
        }

        if (WIFEXITED(status))
        {
            snprintf(buf, sizeof(buf), "[%s] dziecko: %d zakonczylo sie ze statusem: %d\n",
                     who, finished_pid, WEXITSTATUS(status));
            save_log(buf);
        }
        else if (WIFSIGNALED(status))
        {
            snprintf(buf, sizeof(buf), "[%s] dziecko: %d zostalo zabite przez sygnal o numerze: %d\n",
                     who, finished_pid, WTERMSIG(status));
            save_log(buf);
        }
    }
}