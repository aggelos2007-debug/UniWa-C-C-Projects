#include <stdio.h>

int main(void) {
    float amount;
    int ekptosi = 0;
    float posoekpt = 0.0;
    printf("Give total amount: ");
    scanf("%f", &amount);
    if (amount < 100)
        ekptosi = 0;
    else if (amount >= 100 && amount <= 200)
        ekptosi = 5;
    else if (amount >= 200 && amount <= 300)
        ekptosi = 10;
    else if (amount >= 300 && amount <= 400)
        ekptosi = 15;
    else if (amount > 400)
        ekptosi = 20;
    posoekpt = amount * ekptosi / 100.0;
    printf("Gia agores %.2f h ekptosi einai %d%% kai to poso ekptosis einai %.2f\n", amount, ekptosi, posoekpt, amount - posoekpt);
    return 0;
}