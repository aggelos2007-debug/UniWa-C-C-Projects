#include <stdio.h>
#include <stdlib.h>
#include <math.h>


int main(int argc, char *argv[]) {
    float u, r, embadon;
    printf("Dwse upsos kwnou:");
    scanf("%f", &u);
    printf("\n");
    printf("Dwse aktina kwnou:");
    scanf("%f", &r);
    printf("\n");
    embadon = M_PI * r * (r + (sqrt(pow(r,2) + pow(u,2))));
    printf("To embadon tou kwnou einai: %.2f\n", embadon);
    return 0;
}