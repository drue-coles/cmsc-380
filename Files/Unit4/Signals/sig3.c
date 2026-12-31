/*
 * The program loops forever. A signal handler is registered for SIGINT 
 * (interrupt) and SIGTSTP (terminal stop), which can be raised by 
 * ctrl-c and ctrl-z. This overrides the default behaviors for these
 * signals.
 *
 * The same signal handler is registered for SIGKILL, but that signal
 * cannot be caught.
 *
 * kill -2 (or -INT) pid 
 * kill -9 (or -KILL) pid 
 * kill -20 (or -TSTP) pid 
 *
 * File: sig3.c
 * Author: Drue Coles
 */
 
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

void sig_handler(int);

int main() {
    struct sigaction sa;
    sa.sa_handler = sig_handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTSTP, &sa, NULL);
    sigaction(SIGKILL, &sa, NULL); // SIGKILL cannot be caught

    int t = 0;
    while(1) {
        printf("%d\n", ++t);
        sleep(1);
    }
    return 0;
}

void sig_handler(int signo) {
    char buf[99];
    if (signo == SIGINT) {
        strcpy(buf, "SIGINT received and ignored\n");
    }
    if (signo == SIGTSTP) {
        strcpy(buf, "SIGTSTP received and ignored\n");
    }
    if (signo == SIGKILL) {
        // unreachable
        strcpy(buf, "SIGKILL received and ignored \n");
    }
    write(1, buf, strlen(buf));  // async safe
}