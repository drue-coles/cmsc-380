/*
 * Demonstrates interleaved execution of parent and child. Both processes
 * output a random prime less than 10^k for k = 5, 6, 7, 8, 9.
 *
 * gcc -Wall -lm prog4b.c prime
 *
 * The write function is used for unbuffered output. 
 *
 * Author: Drue Coles
 * File: prog4b.c
 */ 

#include <sys/types.h> 
#include <sys/wait.h> 
#include <unistd.h> 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h> // link with -lm
#include <time.h>
#include "prime.h"

int main() {
    int count = 0;
    pid_t pid = fork();
    int seed = getpid();
    char buf[50]; 
    
    if (pid < 0) {
        printf("Fork failed.");
        return 1;
    }
    srand(seed);
    
    // Generate a random prime up to 10^k for k = 5, 6, 7, 8, 9.
    for (int k = 5; k < 10; k++) {
        int n = pow(10, k);
        int prime = get_prime(n);

        if (pid == 0) {
            sprintf(buf, "\t%d. Child: %d\n", ++count, prime);
        } else {
            sprintf(buf, "%d. Parent: %d\n", ++count, prime);
        }
        if (write(1, buf, strlen(buf)) < 0) {
            perror("Write failed.\n");
        }        
    }
    return 0;
} 
