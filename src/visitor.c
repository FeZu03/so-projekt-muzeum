#include "common.h"
#include "log.h"
#include <unistd.h> 
#include <stdio.h>


int main(void) 
{
    pid_t pid = getpid();
    pid_t ppid = getppid();

    char buf[256];
    snprintf(buf, sizeof(buf), "[zwiedzajacy] PID: %d | PPID: %d\n", pid, ppid);
    save_log(buf);
    
    
    
    
    
    return 0; 
}
