#include "common.h"
#include "log.h"
#include <stdio.h> 
#include <unistd.h> 
#include <stdlib.h>
#include <errno.h>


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
    
    
    

    return 0;
}