/*
 * Multithreaded program to output prime numbers.
 *
 * $ gcc -lpthread create1.c prime
 * ./a.out
 * ./a.out 1000000
 *
 * File: create1.c
 * Author: Drue Coles
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "prime.h"

#define NUM_THREADS 5
int worker_number[NUM_THREADS]; // Why does this need to be global?

int max = 10000;           // default bound on random prime
void *print_prime(void *); // prints a random prime less than max

int main(int argc, char **argv) {
	if (argc == 2) { // check command-line argument for bound
		max = atoi(argv[1]);
	}
	srand(time(0));

	pthread_t threads[NUM_THREADS];
	for (int t = 0; t < NUM_THREADS; t++) {
		worker_number[t] = t;
		pthread_create(&threads[t], NULL, print_prime, (void *) &worker_number[t]);
		printf("Main thread: worker %d has thread ID %lu.\n", t, threads[t]);
	}

	pthread_exit(NULL);
}

void *print_prime(void *arg) {
	int id = *((int *)arg);
	int num = get_prime(max);
	printf("\tWorker thread %d: found prime number %d.\n", id, num);
}
