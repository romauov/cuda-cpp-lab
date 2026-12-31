#include <cstdio>

int main () {
    int a = 7, b = 2;
    printf("a / b = %d\n", a / b);
    printf("a %% b = %d\n", a % b);
    printf("static_cast<double>(a) / b = %.2f\n", static_cast<double>(a) / b);
    printf("-7 / 2 = %d\n", -7 / 2);
    printf("-7 %% 2 = %d\n", -7 % 2);
    printf("double x = 1.0 / 3.0; x = %.2f\n", 1.0 / 3.0);
    printf("double x = 1.0 / 3.0; x = %.10f\n", 1.0 / 3.0);
    return 0;
}