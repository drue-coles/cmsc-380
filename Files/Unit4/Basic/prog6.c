/*
 * An orphan is adopted by init. 
 *
 * No longer works as advertised. Linux 3.4 introduced the
 * concept of a "subreaper" — a process that can be designated 
 * to adopt orphans within its subtree instead of init.
 *
 * Author: Drue Coles
 * File: prog6.c
 */
 
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "prime.h"

#define MAX 100000000

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.");
        return 1;
    }
    else if (pid == 0) {
        pid_t parent_pid = getppid();
        printf("Child: My parent is %d.\n\n", parent_pid);
        
        // loop while my parent remains the same
        while (getppid() == parent_pid);
        
        printf("Child: My parent is %d.\n", getppid());
        return 0;
    }
   
    sleep(1);
    for (int i = 10; i <= MAX;  i *= 10) {
        printf("Parent: %d is prime.\n", get_prime(i));
    }
    printf("\n");

    printf("Parent: I am %d. Goodbye.\n\n", getpid());
    sleep(1);
    return 0;
}
