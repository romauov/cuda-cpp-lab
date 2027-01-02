#include <cstdio>

int main() {
    int a = 5;
    int& r = a;
    int* p = &a;

    r = 7;
    printf("a=%d r=%d *p=%d\n", a, r, *p); // 7 7 7

    *p = 9;
    printf("a=%d r=%d *p=%d\n", a, r, *p); // 9 9 9

    printf("&a=%p p=%p\n", (void*)&a, (void*)p);
    return 0;
}