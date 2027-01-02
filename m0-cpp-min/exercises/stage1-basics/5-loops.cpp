#include <cstdio>

int sum_total (int n) {
    printf("%s\n", __func__);
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    return sum;
}

void product_table (int n, int m) {
    printf("%s\n", __func__);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            printf("%d ", i * j);
        }
        printf("\n");
    }
}

void countdown (int n) {
    printf("%s\n", __func__);
    while (n > 0) {
        printf("%d\n", n);
        n--;}
}

int sum_odd (int n, int m) {
    printf("%s\n", __func__);
    int sum = 0;
    for (int i = n; i <= m; i++) {
        if (i % 2 != 0) {
            sum += i;
        }
    }
    return sum;
}
int main () {
    printf("%d\n", sum_total(100));
    product_table(5, 5);
    countdown(5);
    printf("%d\n", sum_odd(1, 20));
    return 0;
}