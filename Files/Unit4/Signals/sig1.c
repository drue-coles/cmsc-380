/*
 * The program loops forever. It can be killed or suspended with ctrl-c or 
 * ctrl-z respectively. When suspended, use ps to confirm. Then use fg
 * (foreground) to unsuspend.
 * 
 * File: sig1.c
 * Author: Drue Coles
 */

#include <unistd.h>    
#include <stdio.h>

int main() {
    printf("This is my life:\n");
    int t = 0;
    while(1) {
        printf("%d. Going to sleep.\n", ++t);
        sleep(1);
        printf("%d. Waking up.\n", ++t);
    }
    return 0;
}
