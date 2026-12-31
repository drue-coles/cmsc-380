/*
 * A process forks a child, which generates a list of large random primes and
 * sends them to the parent through a pipe.
 *
 * Technical note: if parent and child do not close the unused ends of a pipe,
 * EOF will never be returned by the read/write calls.
 *
 * File: pipes.c
 * Author: Drue Coles
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include "prime.h"

#define NUM_PRIMES 5
#define MAX 100000000

int main() {
	int primes[NUM_PRIMES];
	int n = NUM_PRIMES * sizeof(int);
	int fd[2];
	if (pipe(fd) < 0) { // must call pipe before forking
		perror("pipe");
		exit(1);
	}

	if (fork() == 0) {
		close(fd[0]); // child closes input end of pipe
		srand(time(0));

		for (int i = 0; i < NUM_PRIMES; i++) {
			primes[i] = get_prime(MAX);
			printf("\tChild: prime %d = %d.\n", i + 1, primes[i]);
		}
		sleep(1);

		printf("\n\tChild: writing primes to pipe.\n\n");
		if (write(fd[1], primes, n) < 0) {
			perror("write");
			exit(1);
		}
		sleep(2);
		printf("\n\tChild: goodbye.\n\n");
	} else {
		close(fd[1]); // parent closes output end of pipe

		printf("\nParent: waiting to read from pipe.\n\n");
		if (read(fd[0], primes, n) < 0) {
			perror("read");
			exit(1);
		}
		printf("Parent: read operation complete.\n\n");

		for (int i = 0; i < NUM_PRIMES; i++) {
			sleep(1);
			printf("Parent: prime %d = %d.\n", i + 1, primes[i]);
		}
		printf("\nParent: goodbye.\n\n");
	}
	return 0;
}
