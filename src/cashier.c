#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

void handle_sigusr1(int sig)
{
    (void)sig;
    const char msg_sigusr1[] = "[kasjer] dostalem sygnal \n";
    write(STDOUT_FILENO,msg_sigusr1,sizeof(msg_sigusr1) - 1);
}


int main(void){
    
    
    printf("[kasjer] PID: %d | PPID: %d\n",getpid(),getppid());


    struct sigaction sa;
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    /* wywolanie handlera dla SIGUSR1 */
    if (sigaction(SIGUSR1,&sa,NULL) == -1){
        perror("sigaction");
        exit(1);
    }

    pause();
    

    return 0;

}
