/*
 * Creates worker threads to find large primes and outputs the results in
 * sorted order. This version has a bug.
 *
 * gcc -lpthread join2.c prime
 *
 * File: join1.c
 * Author: Drue Coles
 */

#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "prime.h"

#define NUM_PRIMES 5

const int max = 1000000;

int compare_ints(const void *, const void *); // comparator for ints
void *get_prime_wrapper(void *); // wraps get_prime and returns result

int main() {
	pthread_t threads[NUM_PRIMES];
	srand(time(0));

	for (int t = 0; t < NUM_PRIMES; t++) {
		pthread_create(&threads[t], 0, get_prime_wrapper, 0);
		// Why not join the threads here?
	}

	// Join the worker threads to the main thread and fill array
	// with the values returned by the threads.
	int *result;
	int primes[NUM_PRIMES];
	for (int t = 0; t < NUM_PRIMES; t++) {
		pthread_join(threads[t], (void *) &result);
		primes[t] = *result;
	}

	qsort(primes, NUM_PRIMES, sizeof(int), compare_ints);
	for (int i = 0; i < NUM_PRIMES; i++) {
		printf("%d\n", primes[i]);
	}
	return 0;
}

int compare_ints(const void *p, const void *q) {
	int x = (int) *((int *)p);
	int y = (int) *((int *)q);
	return x - y;
}

// problem here
void *get_prime_wrapper(void *t) {
	int prime = get_prime(max);
	pthread_exit((void *) &prime);
}
