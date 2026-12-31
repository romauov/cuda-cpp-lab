#include <cstdio>
#include <vector>

void vector_stats (std::vector<int> v);

int main () {
    std::vector<int> v = {4, -1, 9, 0, 7, 3};
    vector_stats(v);
    int a[5] = {1, 2, 3, 4, 5};
    printf("array elements = ");
    for (size_t i = 0; i < sizeof(a) / sizeof(a[0]); i++) {
        printf("%d ", a[i]);
    }
    printf("\narray size = %zu\n", sizeof(a) / sizeof(a[0]));
    return 0;
}

int min_element (std::vector<int> v) {
    int min = v[0];
    for (size_t i = 1; i < v.size(); i++) {
        if (v[i] < min) {
            min = v[i];
        }
    }
    return min;
}

int max_element (std::vector<int> v) {
    int max = v[0];
    for (size_t i = 1; i < v.size(); i++) {
        if (v[i] > max) {
            max = v[i];
        }
    }
    return max;
}

size_t count_positive (std::vector<int> v) {
    size_t count = 0;
    for (int x: v) {
        if (x > 0)
            count++;
    }
    return count;
}

void vector_stats (std::vector<int> v) {
    printf("vector size = %zu\n", v.size());
    int sum = 0;
    for (int x: v) {
        sum += x;
    }
    printf("vector sum = %d\n", sum);
    printf("vector mean = %.2f\n", static_cast<double>(sum) / v.size());
    printf("vector min = %d\n", min_element(v));
    printf("vector max = %d\n", max_element(v));
    printf("positive count = %zu\n", count_positive(v));
}