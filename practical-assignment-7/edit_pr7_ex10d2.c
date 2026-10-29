#include <stdio.h>
#include <signal.h>
#include <stdlib.h>


void zero_handler(int sig)
;

int main(int argc, char *argv[])
{

    signal(SIGFPE, zero_handler);

    printf("Hello World\n"); 
    int result;  
    int v1, v2;  

    v1 = atoi(argv[1]);  
    v2 = atoi(argv[2]);  
    result = v1/v2;  

    
    printf("Result of Divide by Zero is %d\n", result);   
    return 0;
}

void zero_handler(int sig){
    printf("Division by ZERO not allowed\n");
    exit(-1);
}







