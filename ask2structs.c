#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 80

void read_record(record *p);
void print_record(record x);
void init_record(record *p);
void free_record(record x);

struct person
{
    char *onoma;
    char *diefthinsi;
    char *arithmos;
    char *nomos;
};

typedef struct person record;

int main(void)
{
    record a, b;

    init_record(&a);
    init_record(&b);

    printf("Prwto atomo: \n");
    read_record(&a);

    printf("Deutero atomo: \n");
    read_record(&b);

    print_record(a);
    print_record(b);

    free_record(a);
    free_record(b);

    return 0;
}

void read_record(record *p)
{
    printf("Dwse onoma: ");
    scanf("%s", p->onoma);

    printf("Dwse diefthinsi: ");
    scanf("%s", p->diefthinsi);

    printf("Dwse arithmo: ");
    scanf("%s", p->arithmos);

    printf("Dwse nomo: ");
    scanf("%s", p->nomos);
}

void print_record(record x)
{
    printf("\n%s: %s %s %s\n", x.onoma, x.diefthinsi, x.arithmos, x.nomos);
}

void init_record(record *p)
{
    p->onoma = (char *)malloc(sizeof(char) * SIZE);
    if (p->onoma == NULL)
    {
        printf("Error allocation memory\n");
        exit(1);
    }
    p->diefthinsi = (char *)malloc(sizeof(char) * SIZE);
    if (p->diefthinsi == NULL)
    {
        printf("Error allocation memory\n");
        exit(1);
    }
    p->arithmos = (char *)malloc(sizeof(char) * SIZE);
    if (p->arithmos == NULL)
    {
        printf("Error allocation memory\n");
        exit(1);
    }
    p->nomos = (char *)malloc(sizeof(char) * SIZE);
    if (p->nomos == NULL)
    {
        printf("Error allocation memory\n");
        exit(1);
    }
}

void free_record(record x)
{
    free(x.onoma);
    free(x.diefthinsi);
    free(x.arithmos);
    free(x.nomos);
}