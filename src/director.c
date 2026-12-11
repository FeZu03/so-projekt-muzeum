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
        execl(path, name, NULL);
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

int main(void)
{

    char buf[256];
    snprintf(buf,sizeof(buf),"[dyrektor] PID: %d\n",getpid());
    save_log(buf);


    pid_t pid = spawn_process("./bin/cashier", "cashier");
    pid_t pid2 = spawn_process("./bin/technician", "technician");

  
    snprintf(buf,sizeof(buf),"[dyrektor] PID: %d | kasjer: %d | technik: %d\n",getpid(),pid,pid2);
    save_log(buf);

    save_log("[dyrektor] wysyla do kasjera sygnal nr 1\n");

    if(kill(pid,SIGUSR1) == -1){
        perror("kill");
        exit(1);
    }


    save_log("[dyrektor] wysyla do kasjera sygnal konca pracy\n");
    if(kill(pid,SIGTERM) == -1){
        perror("kill");
        exit(1);
    }




    int status;

    for (;;) {
        pid_t finished_pid = wait(&status);

        if (finished_pid == -1) {
            if (errno == ECHILD) {
                save_log("[dyrektor] wszystkie dzieci zakonczyly prace\n");
                break;
            }
            else {
                perror("wait");
                exit(1);
            }
        }
        else {
            if (WIFEXITED(status)) {
                snprintf(buf,sizeof(buf),"[dyrektor] dziecko: %d zakonczylo sie ze statusem: %d\n",finished_pid, WEXITSTATUS(status));
                save_log(buf);
            }
            else {
                if(WIFSIGNALED(status)) {
                    snprintf(buf,sizeof(buf),"[dyrektor] dziecko: %d zostalo zabite przez sygnal o numerze: %d \n",finished_pid,WTERMSIG(status));
                    save_log(buf);
                }
            }
        }
    }

    return 0;
}