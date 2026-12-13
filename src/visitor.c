#include "common.h"
#include "log.h"
#include <unistd.h> 
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
    fprintf(stderr, "Uzycie: ./bin/visitor numer_zwiedzajacego\n");
    exit(1);
    }

    char *end;
    errno = 0;
    long num = strtol(argv[1], &end, 10);

    if (end == argv[1] || *end != '\0' || errno == ERANGE || num <= 0)
    {
    fprintf(stderr, "Blad: niepoprawny numer zwiedzajacego '%s'\n", argv[1]);
    exit(1);
    }

    pid_t pid = getpid();
    pid_t ppid = getppid();

    char buf[256];
    snprintf(buf, sizeof(buf), "[zwiedzajacy %ld] PID: %d | PPID: %d\n", num, pid, ppid);
    save_log(buf);
    
    
    
    
    
    return 0; 
}
