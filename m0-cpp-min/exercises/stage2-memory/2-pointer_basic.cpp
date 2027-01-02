#include <cstdio>

int main () {
    int a = 5;
    int* p = &a;
    printf("p=%p\n", (void*)p);
    printf("*p=%d\n", *p);
    *p = 7;
    printf("a=%d\n", a);
    int* q = nullptr;
    printf("q=%p\n", (void*)q);
    return 0;
}