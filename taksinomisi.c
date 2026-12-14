#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define n 10

int main(int argc, char *argv[])
{

    clock_t start1, end1, start2, end2; // metablites gia xrono

    double bubble_time, selection_time; // apotelesma xronou se sec

    int a[n], i, j, temp1, max_index, temp2; // metablites gia tis tajinomiseis

    srand(time(NULL)); // allagh random akeraiwn kathe fora

    for (i = 0; i < n; i++)
    {
        a[i] = rand() % 100;
        printf("%d\n", a[i]);
    }

    start1 = clock(); // arxh xronou ektelesis bubble sort

    for (i = 0; i < n - 1; i++) // bubble sort
    {
        for (j = n - 1; j > i + 1; j--)
        {
            if (a[j] < a[j - 1])
            {
                temp1 = a[j];
                a[j] = a[j - 1];
                a[j - 1] = temp1;
            }
        }
    }

    end1 = clock(); // telos xronou ektelesis bubble sort

    bubble_time = ((double)(end1 - start1)) / CLOCKS_PER_SEC; // upologismos xronou ektelesis bubble sort k metatropi se sec

    printf("Bubble sort time: %f seconds\n", bubble_time);

    start2 = clock(); // arxh xronou ektelesis selection sort

    for (i = 0; i < n - 1; i++)
    {
        max_index = 0;
        for (j = 1; j < n - i; j++)
        {
            if (a[j] > a[max_index])
            {
                max_index = j;
            }
        }
        if (max_index != n - i - 1)
        {
            temp2 = a[n - i - 1];
            a[n - i - 1] = a[max_index];
            a[max_index] = temp2;
        }
    }

    end2 = clock(); // telos xronou ektelesis selection sort

    selection_time = ((double)(end2 - start2)) / CLOCKS_PER_SEC; // upologismos xronou ektelesis selection sort k metatropi se sec

    printf("Selection Sort time: %f seconds\n", selection_time);

    if (bubble_time < selection_time) // sugkrish poio apo ta duo htan pio grhgoro
        printf("Bubble Sort was faster\n");
    else if (bubble_time > selection_time)
        printf("Selection Sort was faster\n");
    else
        printf("Both sorts time are equal");

    return 0;
}