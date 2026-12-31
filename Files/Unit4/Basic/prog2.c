/*
 * The output of this program is mysterious. Once the problem is understood, it
 * is easy to fix.
 *
 * Note: the use of fork's return value is idiomatic, but the value really
 * should be checked for failure.
 *
 * Author: Drue Coles
 * File: prog2.c
 */

#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  printf("Parent: I am %d.", getpid());

  // The parent waits for the child as it counts down from 3. When the child
  // reaches 1 and terminates, the parent then says goodbye.
  if (fork() == 0) {
    printf("\n\n\tChild: I am %d.\n", getpid());
    for (int i = 3; i > 0; i--) {
      printf("\t%d\n", i);
      sleep(1);
    }
    printf("\tChild: I am done.\n\n");
  } else {
    printf("\nParent: I am waiting for my child.\n");
    wait(NULL);
    printf("Parent: Goodbye.\n");
  }
  return 0;
}
