/*
 * The program forks a child, who flourishes for one second and then 
 * terminates, at which point the OS raises a SIGCHLD signal. It is
 * caught and handled by outputting a message and setting a global
 * variable to be checked by the parent.
 *
 * File: sig4.c
 * Author: Drue Coles
 */
 
#include <sys/types.h>  
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

void sig_handler(int);

int done = 0;

int main() {
    struct sigaction sa;
    sa.sa_handler = sig_handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGCHLD, &sa, NULL);
  
    if (fork() == 0) {
        printf("\tChild: starting.\n");
        sleep(3);
        printf("\tChild: ending.\n");
        sleep(3);
        return 0;
    }

    int count = 0;
    while(!done) {
        printf("Parent: %d\n", ++count);
        sleep(1);
    }
    printf("Parent: goodbye.\n");
    return 0;
}

void sig_handler(int signo) {
    char buf[99];
    strcpy(buf, "Parent: I have received SIGCHLD.\n");
    if (write(1, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }
    done = 1;
}