/*
 * Outputs the array element at an index specified by the user. If out of
 * bounds, a segmentation fault may result, in which case the OS raises the 
 * SIGSEGV signal.
 *
 * File: sig5.c
 * Author: Drue Coles
 */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void sig_handler(int);

int main() {
  struct sigaction sa;
  sa.sa_handler = sig_handler;
  sa.sa_flags = 0;
  sigemptyset(&sa.sa_mask);
  sigaction(SIGSEGV, &sa, NULL);

  const int array_size = 10;
  int arr[array_size];
  for (int i = 0; i < array_size; i++) {
      arr[i] = i;
  }

  int n;
  while (1) {
    printf("Which array element would you like to access? ");
    scanf("%d", &n);
    printf("The element at index %d is %d.\n\n", n, arr[n]);
  }

  return 0;
}

void sig_handler(int signo) {
  char buf[99];
  strcpy(buf, "I have received SIGSEGV.\n");
  if (write(1, buf, strlen(buf)) < 0) {
    perror("write");
  }
  exit(1); // What happens without this?
}