#include <cstdio>

int main () {
    int a = 5;
    double b = 3.14;
    float c = 2.71f;
    char d = 'A';
    bool e = true;
    long long f = 123456789012345LL;
    size_t g = 42;

    printf("a=%d %zu bytes\n", a, sizeof(a));
    printf("b=%f %zu bytes\n", b, sizeof(b));
    printf("c=%f %zu bytes\n", c, sizeof(c));
    printf("d=%c %zu bytes\n", d, sizeof(d));
    printf("e=%s %zu bytes\n", e ? "true" : "false", sizeof(e));
    printf("f=%lld %zu bytes\n", f, sizeof(f));
    printf("g=%zu %zu bytes\n", g, sizeof(g));
    return 0;
}