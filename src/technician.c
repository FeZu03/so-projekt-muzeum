#include "log.h"
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>


int main(void){
    
    char buf[256];
    snprintf(buf,sizeof(buf),"[technician] PID: %d | PPID: %d\n",getpid(),getppid());
    save_log(buf);
    

    return 0;

}
