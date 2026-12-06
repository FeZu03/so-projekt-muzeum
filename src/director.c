#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void) {
    
    pid_t pid = fork();
    if(pid == -1){
        perror("fork");
        exit(1);
    }   
    else if(pid == 0){
        execl("./bin/cashier", "cashier", NULL);
        perror("execl");
        exit(1);
    } 
    else {
        printf("[dyrektor] PID: %d | Pid dziecka: %d\n",getpid(),pid);
        int status;
        pid_t finished_pid = wait(&status);

        if(finished_pid == -1){
            perror("wait");
            exit(1);
        }
        else{
            if (WIFEXITED(status))
            {
                printf("[dyrektor] dziecko: %d zakonczylo sie ze statusem: %d\n", finished_pid, WEXITSTATUS(status)); 
            }
            else{
                printf("[dyrektor] dziecko %d napotkalo jakis problem\n", finished_pid);
                }
            
            }



    }
    
    return 0;
 }
