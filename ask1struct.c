#include <stdio.h>
#include <math.h>

struct point
{
    float x;
    float y;
};

void read_point(struct point *p);
float eukleidia_apostasi(struct point A, struct point B);

int main(void)
{
    struct point a, b;
    printf("1o simeio: \n");
    read_point(&a);
    printf("2o simeio: \n");
    read_point(&b);
    printf("H eukleidia apostasi: %.3f\n", eukleidia_apostasi(a, b));
    return 0;
}

void read_point(struct point *p)
{

    printf("Dwse tin x sintetagmeni: ");
    scanf("%f", &p->x);

    printf("Dwse tin y sintetagmeni: ");
    scanf("%f", &p->y);
}

float eukleidia_apostasi(struct point A, struct point B)
{
    return sqrt(pow(A.x - B.x, 2) + pow(A.y - B.y, 2));
}
