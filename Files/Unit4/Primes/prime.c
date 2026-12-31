// Author: Drue Coles
// File: prime.c

#include <stdlib.h>
#include "prime.h"

int is_prime(int n) {
    if (n < 2) {
        return 0;
    }

    // search for divisor
    for (int div = 2; div < n; div++) {
        if (n % div == 0) {
            return 0;
        }
    }
    return 1;
}

int get_prime(int n) {
    while (1) {
        int k = rand() % n;
        if (is_prime(k))
            return k;
    }
}
