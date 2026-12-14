#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define g 9.81

int main(int argv, char *argc[]) {
    float s, u, t;
    printf("Dwse xrono ptwsis se deuterolepta: ");
    scanf("%f", &t);
    s = 1/2.0 * g * pow(t,2);
    u = g * t;
    printf("H apostash pou dienise to swma se %.2f s einai: %.2f m\n", t, s);
    printf("H taxuthta pou aneptukse to swma se %.2f s einai: %.2f m/s\n", t, u);
    return 0;
}