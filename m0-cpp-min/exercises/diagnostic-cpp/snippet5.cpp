#include <cstdio>
#include <cassert>

#define SQUARE(x) ((x) * (x))

int check_positive(int n) {
    assert(n >= 0);
    return n * 2;
}

int main() {
    int a = 2 + 3;
    printf("%d\n", SQUARE(a));
    printf("%d\n", check_positive(4));
    // printf("%d\n", check_positive(-1));  // ← что будет, если раскомментировать?
}
