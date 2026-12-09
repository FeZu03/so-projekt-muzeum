#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>

volatile sig_atomic_t got_signal = 0;
volatile sig_atomic_t end_signal = 0;

 /* Handler Sigusr1 */
void handle_sigusr1(int sig)
{
    (void)sig;
    got_signal = 1;
}
 /* Handler Sigterm - koniec pracy */
void handle_sigterm(int sig)
{
    (void)sig;
    end_signal = 1;
}


int main(void){

    struct sigaction sa;
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    /*maski*/
    sigset_t block_set;
    sigset_t wait_set;

    if(sigemptyset(&wait_set) == -1)
    {
        perror("sigemptyset");
        exit(1);
    }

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

    if(sigaddset(&block_set,SIGTERM) == -1)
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

        sa.sa_handler = handle_sigterm;

    /* wywolanie handlera dla Sigterm */
    if (sigaction(SIGTERM,&sa,NULL) == -1)
    {
        perror("sigaction");
        exit(1);
    }



    printf("czekam\n");

    /* zasniecie z czysta maska */
    for (;;){
    if(sigsuspend(&wait_set) == -1 && errno != EINTR)
    {
        perror("sigsuspend");
        exit(1);
    }
    
    if(got_signal == 1)
    {
        printf("Dostalem sygnal nr 1\n");
        got_signal = 0;
    }

    if(end_signal == 1) 
    {
        printf("Kasjer zakonczyl prace\n");
        break;
    }

    }

    
    
    
    printf("koniec roboty\n");
    return 0;

}
