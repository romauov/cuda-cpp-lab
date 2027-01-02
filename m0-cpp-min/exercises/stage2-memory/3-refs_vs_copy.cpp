#include <cstdio>

int main () {
    int a = 5;
    int& r = a;
    r = 7;
    printf("a=%d r=%d\n", a, r);

    int b = a;
    b = 100;
    printf("a=%d b=%d\n", a, b);
}