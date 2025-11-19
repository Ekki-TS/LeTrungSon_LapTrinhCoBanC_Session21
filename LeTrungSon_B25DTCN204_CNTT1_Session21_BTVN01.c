#include <stdio.h>
#include <string.h>

struct Car {
    char model[50];
    int year;
    float price;
};

int main() {
    struct Car myCar;

    strcpy(myCar.model, "Exciter 999");
    myCar.year = 2025;
    myCar.price = 13579;

    printf("Thong tin xe:\n");
    printf("Model: %s\n", myCar.model);
    printf("Nam san xuat: %d\n", myCar.year);
    printf("Gia: %f VND\n", myCar.price);

    return 0;
}
