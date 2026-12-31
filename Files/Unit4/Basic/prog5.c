/*
 * How many processes are created? Each process outputs its pid, so an 
 * equivalent question is: how many lines of output are generated?
 *
 * Author: Drue Coles
 * File: prog5.c
 */
 
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
   fork();
   fork();
   fork();
   fork();
   printf("%d\n", getpid());
   return 0;
}
