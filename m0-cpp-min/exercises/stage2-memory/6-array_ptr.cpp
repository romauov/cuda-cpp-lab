#include <cstdio>

int main () {
    int arr[3] = {1, 2, 3};
    int* q = arr; // q points to the first element of arr
    printf("%d\n", *q);
    printf("%d\n", q[1]);
    printf("%d\n", *(q + 2));
    printf("%p\n", (void*)q);
    printf("%p\n", (void*)(q + 1));
    printf("%p\n", (void*)(q + 2));
    printf("%zu\n", sizeof(arr));
    printf("%zu\n", sizeof(q));
    for (int* it = arr; it < arr + 3; ++it) {
        printf("%d\n", *it);
    }
    return 0;
}