#include <stdio.h>

int main(int argc, char *argv[]) {
    int n, i = 1, sum = 0;
    printf("Dwse n: ");
    scanf("%d", &n);
    for( i = 1; i <= n; i++) {
        sum = sum + i;
    }
    printf("Sum = %d\n", sum);
    i = 1;
    while( i <= n) {
        if( i % 2 != 0)
            printf("Perittos: %d\n", i);
        i++;
    }
    i = 1;
    do {
        if( i % 2 == 0) 
            printf("Artios: %d\n", i);
        i++;
    } while( i <= n);
    return 0;
}