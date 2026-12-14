#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *atgv[]) {

    float moires, sin, cos, tan;
    printf("Dwse moires gwnias: ");
    scanf("%f", &moires);
    float aktinia = moires * ( M_PI / 180.0 );
    sin = sinf(aktinia);
    cos = cosf(aktinia);
    tan = tanf(aktinia);
    printf("To hmitono twn %.2f moirwn einai: %.2f\n", moires, sin);
    printf("To sunimitono twn %.2f moirwn einai: %.2f\n", moires, cos);
    printf("H efaptomeni twn %.2f moirwn einai: %.2f\n", moires, tan);
    return 0;

}