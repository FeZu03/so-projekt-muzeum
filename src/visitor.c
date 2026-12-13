#include "common.h"
#include "log.h"
#include <unistd.h> 
#include <time.h>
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

    
    /* Losowanie cech zwiedzajacego */
    
    srand((unsigned int)(time(NULL) + getpid()));

    //wiek
    int age = rand() % (AGE_MAX - AGE_MIN + 1) + AGE_MIN;


    //plec
    char gender;

    if (rand() % 2 == 0)
    {
        gender = 'K';
    }
    else
    {
        gender = 'M';
    }

    // czy z Unii
    bool eea;

    if (rand() % 100 < NON_EEA_PERCENT)
    {
        eea = false;
    }
    else
    {
        eea = true;
    }

    snprintf(buf, sizeof(buf), "[zwiedzajacy %ld] wiek: %d | plec: %c | EOG: %d\n",num, age, gender, eea);
    save_log(buf);
    
    
    
    return 0; 
}
