#include <cstdio>

int clamp (int x, int lo, int hi) {
    if (x < lo) {
        return lo;
    } else if (x > hi) {
        return hi;
    } else {
        return x;
    }
}

int main () {
    printf("%d\n", clamp(5, 0, 10));
    printf("%d\n", clamp(-1, 0, 10));
    printf("%d\n", clamp(99, 0, 10));
    return 0;
}
