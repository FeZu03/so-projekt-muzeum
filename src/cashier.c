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

    struct sigaction sa;
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigset_t block_set;

    if(sigemptyset(&block_set) == -1)
    {
        perror("sigemptyset");
        exit(1);
    }

    if(sigaddset(&block_set,SIGUSR1) == -1)
    {
        perror("sigaddset");
        exit(1);
    }

    /* blokowanie */
    if(sigprocmask(SIG_BLOCK,&block_set,NULL) == -1)
    {
        perror("sigprocmask");
        exit(1);
    }
    
        printf("[kasjer] PID: %d | PPID: %d\n",getpid(),getppid());

        /* wywolanie handlera dla SIGUSR1 */
    if (sigaction(SIGUSR1,&sa,NULL) == -1)
    {
        perror("sigaction");
        exit(1);
    }



    if(sigprocmask(SIG_UNBLOCK,&block_set,NULL) == -1)
    {
        perror("sigprocmask");
        exit(1);
    }
    /* odblokowanie */

    return 0;

}
