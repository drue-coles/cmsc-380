/*
 * Demonstrates interleaved execution of parent and child. Both processes
 * output a random prime less than 10^k for k = 5, 6, 7, 8, 9.
 *
 * gcc -Wall -c prime.c -o prime
 * gcc -Wall -lm prog4a.c prime
 *
 * Runs fine, but try redirecting the output to a file. 
 *
 * Ordinarily, stdout is line buffered, but when redirecting to a file, it 
 * is fully buffered, so output is written only when the buffer is full or 
 * the process terminates. 
 *
 * Author: Drue Coles
 * File: prog4a.c
 */

#include "prime.h"
#include <math.h> // link with -lm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  int count = 0;
  pid_t pid = fork();
  int seed = getpid();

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
      printf("\t%d. Child: %d\n", ++count, prime);
    } else {
      printf("%d. Parent: %d\n", ++count, prime);
    }
  }

  if (pid > 0) {
    wait(0);
  }
  return 0;
}
