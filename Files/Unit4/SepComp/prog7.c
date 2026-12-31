#include <stdio.h>
#include "prime.h"

int main() {
  int num = get_prime(1000000000);
  printf("Random prime less than a billion: %d \n", num);
  return 0;
}