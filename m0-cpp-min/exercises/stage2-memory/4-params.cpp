#include <cstdio>

void by_value (int x) {
    x = 100;
}

void by_reference (int& x) {
    x = 200;
}

void by_pointer (int* x) {
    *x = 300;
}

void by_const_reference (const int& x) {
    // x = 400; // This line would cause a compilation error because x is const
}

int main () {
    int a = 5;
    printf("Before by_value: a=%d\n", a);
    by_value(a);
    printf("After by_value: a=%d\n", a);

    printf("Before by_reference: a=%d\n", a);
    by_reference(a);
    printf("After by_reference: a=%d\n", a);

    printf("Before by_pointer: a=%d\n", a);
    by_pointer(&a);
    printf("After by_pointer: a=%d\n", a);

    printf("Before by_const_reference: a=%d\n", a);
    by_const_reference(a);
    printf("After by_const_reference: a=%d\n", a);

    return 0;
}