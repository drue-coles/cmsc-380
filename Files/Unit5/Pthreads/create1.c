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

int max = 10000;           // default bound on random prime
void *print_prime(void *); // prints a random prime less than max

int main(int argc, char **argv) {
	if (argc == 2) { // check command-line argument for bound
		max = atoi(argv[1]);
	}
	srand(time(0));

	const int num_threads = 5;
	pthread_t threads[num_threads];
	for (int t = 0; t < num_threads; t++) {
		printf("Main thread: creating worker %d\n", t);
		pthread_create(&threads[t], null, print_prime, (void *) &t);
	}

	pthread_exit(NULL);
}

void *print_prime(void *arg) {
	int id = *((int *)arg);
	int num = get_prime(max);
	printf("\tWorker thread %d: found prime number %d.\n", id, num);
}
