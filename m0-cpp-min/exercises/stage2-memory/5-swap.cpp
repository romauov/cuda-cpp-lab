#include <cstdio>
// Swap the values of a and b
void swap_ref(int& x, int& y) {
    int temp = x;
    x = y;
    y = temp;
}

void swap_ptr(int* x, int* y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

int main () {
    int a = 5;
    int b = 10;

    printf("Before swap by reference: a=%d, b=%d\n", a, b);

    swap_ref(a, b);

    printf("After swap by reference: a=%d, b=%d\n", a, b);

    printf("Before swap by pointer: a=%d, b=%d\n", a, b);

    swap_ptr(&a, &b);

    printf("After swap by pointer: a=%d, b=%d\n", a, b);

    return 0;
}