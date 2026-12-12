#include "log.h"
#include "common.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>
#include <fcntl.h>
#include <string.h>
#include <sys/resource.h>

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

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr,"Uzycie: ./bin/director liczba_zwiedzajacych\n");
        exit(1);
    }

    char *end;
    errno = 0;

    long visitors = strtol(argv[1], &end, 10);



    if (end == argv[1] || *end != '\0')
    {
        fprintf(stderr, "Blad: '%s' nie jest poprawna liczba\n", argv[1]);
        exit(1);
    }

    if (errno == ERANGE)
    {
        fprintf(stderr, "Podano za duza liczbe!\n");
        exit(1);
    }

    if (visitors <= 0)
    {
        fprintf(stderr, "Liczba zwiedzajacych musi byc wieksza od 0\n");
        exit(1);
    }

    struct rlimit limit;

    if(getrlimit(RLIMIT_NPROC, &limit) == -1)
    {
        perror("getrlimit");
        exit(1);
    }

    if(limit.rlim_cur != RLIM_INFINITY &&
        (rlim_t)visitors + PROCESS_RESERVE > limit.rlim_cur)
    {   
        fprintf(stderr, "Za duzo zwiedzajacych: limit procesow to %lu\n",
        (unsigned long)limit.rlim_cur);
        exit(1);
    }

    char buf[256];
    snprintf(buf,sizeof(buf),"[dyrektor] PID: %d\n",getpid());
    save_log(buf);

    snprintf(buf, sizeof(buf), "[dyrektor] liczba zwiedzajacych: %ld\n", visitors);
    save_log(buf);

    snprintf(buf, sizeof(buf), "[dyrektor] limit procesow: %lu\n", (unsigned long)limit.rlim_cur);
    save_log(buf);

    char visitors_str[32];
    snprintf(visitors_str, sizeof(visitors_str), "%ld", visitors);

    pid_t pid = spawn_process("./bin/cashier", "cashier", NULL);
    pid_t pid2 = spawn_process("./bin/technician", "technician", NULL);
    pid_t pid_gen = spawn_process("./bin/generator","generator", visitors_str);

  
    snprintf(buf,sizeof(buf),"[dyrektor] PID: %d | kasjer: %d | technik: %d | generator: %d\n",getpid(),pid,pid2,pid_gen);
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