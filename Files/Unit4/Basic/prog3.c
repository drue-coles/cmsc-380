/*
 * What is the output?
 *
 * Author: Drue Coles
 * File: prog3.c
 */

#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int x = 0;
    pid_t pid = fork();
    if (pid < 0) {
        printf("Fork failed.");
        return 1;
    }
    else if (pid == 0) {
        x++;
    }
    else {
        wait(NULL);
        printf("%d\n", x);
    }  
    printf("%d\n", x);
    return 0;
}
