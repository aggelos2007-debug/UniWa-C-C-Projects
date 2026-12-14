#include <stdio.h>

int mystrlen(char *);

int main(void)
{
    char lexi[20];
    int len;
    printf("Enter a word: ");
    scanf("%s", lexi);
    len = mystrlen(lexi);
    printf("The word %s has %d letters\n", lexi, len);
    return 0;
}

int mystrlen(char *str)
{
    int i;
    for (i = 0; str[i] != '\0'; i++)
        ;
    return i;
}