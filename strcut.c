#include <stdio.h>
#include <string.h>

char *mystrcut(char *, char *);

int main(void)
{
    char a[40], b[20];
    printf("Enter a string:");
    scanf("%s", a);
    getchar(); // to clear the newline character from the buffer
    printf("Enter another one:");
    fgets(b, 20, stdin);     // to capture the newline character left by previous scanf
    b[strlen(b) - 1] = '\0'; // remove the newline character
    printf("The cut string is: %s\n", mystrcut(a, b));
    return 0;
}

char *mystrcut(char *dest, char *src)
{
    int lensrc = strlen(src);
    int lendest = strlen(dest);
    for (int i = 0; i <= lensrc; i++)
    {
        dest[lendest + i] = src[i]; // or *(src + i)
    }
    return dest;
}