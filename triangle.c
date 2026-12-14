#include <stdio.h>

int i, j;

int main(void) {
    for (i=1; i<=8; i++) {
        for (j=1; j<=i; j++)
            printf("X");
        printf("\n");
    }
    return 0;
}