#include "process.h"
#include "common.h"
#include "log.h"
#include <stdio.h> 
#include <unistd.h> 
#include <stdlib.h>
#include <errno.h>
#include <time.h>


int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        fprintf(stderr, "Uzycie: ./bin/generator liczba_zwiedzajacych\n");
        exit(1);
    }

    char *end;
    errno = 0;
    long count = strtol(argv[1], &end, 10);

    if (end == argv[1] || *end != '\0')
    {
        fprintf(stderr, "Blad: '%s' nie jest poprawna liczba\n", argv[1]);
        exit(1);
    }

    if (errno == ERANGE)
    {
        fprintf(stderr, "Blad: podana liczba jest za duza\n");
        exit(1);
    }

    if (count <= 0)
    {
        fprintf(stderr, "Blad: liczba zwiedzajacych musi byc wieksza od 0\n");
        exit(1);
    }

    char buf[256];
    snprintf(buf,sizeof(buf),"[generator] PID: %d | PPID: %d\n",getpid(),getppid());
    save_log(buf);

    snprintf(buf, sizeof(buf), "[generator] ma utworzyc %ld zwiedzajacych\n", count);
    save_log(buf);
    


    srand((unsigned int)(time(NULL) + getpid()));

    for (long i = 1; i <= count; i++)
    {
        int delay_ms = rand() % (ARRIVAL_DELAY_MAX_MS - ARRIVAL_DELAY_MIN_MS + 1) + ARRIVAL_DELAY_MIN_MS;
        snprintf(buf, sizeof(buf), "[generator] przerwa przed zwiedzajacym %ld: %d ms\n", i, delay_ms);
        save_log(buf);

        struct timespec delay;
        delay.tv_sec = delay_ms / 1000;
        delay.tv_nsec = (delay_ms % 1000) * 1000000;

        if (nanosleep(&delay,NULL) == -1) 
        {
            perror("nanosleep");
            exit(1);
        }
        char num_str[32];
        snprintf(num_str, sizeof(num_str), "%ld", i);
        spawn_process("./bin/visitor", "visitor", num_str);
    }
    
    wait_for_children("generator");

    return 0;
}