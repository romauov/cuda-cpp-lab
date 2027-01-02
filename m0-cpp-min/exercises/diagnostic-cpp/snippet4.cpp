#include <cstdio>

int main() {
    int* p = new int[4];
    for (int i = 0; i < 4; ++i) p[i] = i + 1;
    int* q = p;
    q[2] = 20;
    printf("%d %d\n", p[2], *(q + 3));
    delete[] p;
    // printf("%d\n", p[2]);  // ← что будет, если раскомментировать?
    p = nullptr;
    printf("%d\n", p == nullptr);
}
