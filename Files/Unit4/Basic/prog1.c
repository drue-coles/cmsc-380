/*
 * Demonstrates the use of fork, exec, and wait.
 *
 * Author: Drue Coles
 * File: prog1.c
 */ 

#include <sys/types.h> // pid_t
#include <sys/wait.h>  // wait
#include <unistd.h>    // fork, execlp
#include <stdlib.h>    // exit
#include <stdio.h>

int main() {
    pid_t pid = fork(); 
    if (pid < 0) {
        printf("Could not fork.\n");
        exit(1);
    }

    printf("Hello from %d.\n", getpid());

    if (pid == 0) { 
        printf("\n%d is about to call exec. Farewell.\n\n", getpid());  
        execlp("/bin/ls", "ls", "-l", NULL);
        exit(1); // should not get here
    }
    
    wait(NULL);
    printf("\nGoodbye from %d.\n", getpid());
    return 0;
}
