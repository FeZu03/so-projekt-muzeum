#include "common.h"
#include "log.h"
#include <stdio.h> 
#include <unistd.h> 


int main(void) 
{
    char buf[256];
    snprintf(buf,sizeof(buf),"[generator] PID: %d | PPID: %d\n",getpid(),getppid());
    save_log(buf);
    
    
    

    return 0;
}