#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>


void save_log(const char* message)
{
    int log = open("logs.txt", O_WRONLY | O_CREAT | O_APPEND, 0600);

    if(log == -1){
        perror("open");
        exit(1);
        
    } 

     if(write(log, message,strlen(message)) == -1)
     {
        perror("write");
        exit(1);
     }

    if(close(log) == -1)
    {
        perror("close");
        exit(1);
    }

}
