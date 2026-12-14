#include <stdio.h>

int main(void)
{
    int x;
    int *p;

    p = &x;

    x = 5;
    printf("x = %d\t  *p = %d\t  &x = %d\t  p = %d", x, *p, &x, p);
    *p = 8;
    printf("\nx = %d\t  *p = %d\t  &x = %d\t  p = %d", x, *p, &x, p);
    x = 9;
    printf("\nx = %d\t  *p = %d\t  &x = %d\t  p = %d", x, *p, &x, p);
    return 0;
}