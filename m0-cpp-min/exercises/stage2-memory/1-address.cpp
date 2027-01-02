#include <cstdio>

int main () {
    int a = 5;
    double b = 2.5;
    printf("a=%d %zu bytes\n @ %p\n", a, sizeof(a), (void*)&a);
    printf("b=%f %zu bytes\n @ %p\n", b, sizeof(b), (void*)&b);
    return 0;
}