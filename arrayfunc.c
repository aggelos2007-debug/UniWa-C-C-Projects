#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define n 10

void fillarray(int *, int);
void printarray(int *, int);
void addnum2array(int *, int, int);

int main(void)
{
    int pin[n];
    srand(time(NULL));
    printarray(pin, n);
    fillarray(pin, n);
    printarray(pin, n);
    addnum2array(pin, n, 6);
    printarray(pin, n);
    return 0;
}

void fillarray(int *pin, int m)
{
    for (int i = 0; i < m; i++)
    {
        pin[i] = rand() % 90; // Fill with random numbers from 0 to 89 and *(pin + i) is adding pointer arithmetic
    }
}

void printarray(int *pin, int m)
{
    for (int i = 0; i < m; i++)
    {
        printf("%3d", pin[i]); // %3d is for showing 3 spaces for each number
        printf("\n");
    }
}

void addnum2array(int *pin, int m, int num)
{
    for (int i = 0; i < m; i++)
    {
        pin[i] += num; // Adding num to each element in the array
    }
}