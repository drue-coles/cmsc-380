/*
 * Demonstrates how to send a kill signal to a process from the command line. 
 * The program forks a child, then both parent and child loop forever. In a
 * separate terminal, use ps -el | grep a.out to get the pids for the child
 * and parent. Use these to kill the child first and then the parent.
 *
 * kill -SIGINT <pid>
 *
 * File: sig2.c
 * Author: Drue Coles
 */

#include <unistd.h>    
#include <stdio.h>

int main() {
    int t = 0;
    if (fork() == 0) {
        while(1) {
            printf("\t%d. Child is going to sleep.\n", ++t);
            sleep(1);
            printf("\t%d. Child is now awake.\n", ++t);
        }
    }
    while (1) {
        printf("%d. Parent is going to sleep.\n", ++t);
        sleep(1);
        printf("%d. Parent is now awake.\n", ++t);
    }
    return 0;
}