#include <stdio.h>
#include <unistd.h>


int main(void){
    
    
    printf("[technician] PID: %d | PPID: %d\n",getpid(),getppid());
    
    

    return 0;

}
