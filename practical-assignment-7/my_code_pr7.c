#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>


void change_flag(int sig);
void my_sleep(int sec_count);


volatile sig_atomic_t flag = 0;


int main(int argc, char *argv[]){
    signal(SIGALRM, change_flag);
    signal(SIGINT, change_flag);
    
    int sec_count = atoi(argv[1]);
    
    if (sec_count <= 0){
        printf("Seconds count must be positive\n");
        return -1;
    }
    
    printf("Waiting for %d seconds\n", sec_count);
    my_sleep(sec_count);
    printf("End waiting %d seconds\n", sec_count);
    
    return 0;
}

void my_sleep(int sec_count){
    flag = 0;
    int old_bum = alarm(sec_count);
    
    while (flag == 0){
        pause();
    }
    
    if (old_bum > sec_count){
        alarm(old_bum - sec_count);
    }
}

void change_flag(int sig){
    if (sig == SIGALRM){
        flag = 1;
    }
    else {
        printf("\nMiss Ctrl + C, restart\n");
        fflush(stdout);
    }
}



