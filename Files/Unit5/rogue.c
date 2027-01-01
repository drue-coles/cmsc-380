/*
 * Creates 100 forever-looping threads.
 *
 * $gcc -lpthread rogue.c 
 *
 * File: rogue.c
 * Author: Drue Coles
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *looper(void *); 

int main(int argc, char *argv[]) {
    const int num_threads = 100;
    pthread_t thread[num_threads];
    for (int i = 0; i < num_threads; i++) {   
        pthread_create(&thread[i], NULL, looper, NULL); 
    }
    pthread_exit(NULL); // Why?
}

void *looper(void *t) {    
    while (1);
}
