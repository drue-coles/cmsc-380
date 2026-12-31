/*
 * The program loops forever. A signal handler is registered for SIGUSR1,
 * a user-defined signal. 
 *
 * When running:
 * 1. Raise standard signals like SIGINT (ctrl-c) and SIGTSTP (ctrl-z). 
 * 2. Raise custom signal on the command line: kill -10 (or -USR1) pid.
 * 3. Terminate with: kill -9 pid.
 *
 * File: sig6.c
 * Author: Drue Coles
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

void sig_handler(int);

int main() {
    struct sigaction sa;
    sa.sa_handler = sig_handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL); // for user-defined signal
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTSTP, &sa, NULL);

    printf("Looping forever...\n");
    while(1);
    return 0;
}

void sig_handler(int signo) {
    char buf[99];
    if (signo == SIGUSR1) {
        strcpy(buf, "I have received SIGUSR1.\n");
    } else {
        strcpy(buf, "I have received a standard signal.\n");
    }
    if (write(1, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }
}