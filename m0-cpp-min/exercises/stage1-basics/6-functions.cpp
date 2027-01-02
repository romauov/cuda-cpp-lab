#include <cstdio>

int sum_to(int n);
double mean(double a, double b);
void print_line(int n);
void try_change(int x);

int main() {
    printf("%d\n", sum_to(100));
    printf("%.2f\n", mean(3.0, 5.0));
    print_line(5);
    int a = 5; 
    printf("a = %d\n", a);
    try_change(a);
    printf("a = %d\n", a);
    return 0;
}

int sum_to (int n) {
    printf("%s\n", __func__);
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    return sum;
}

double mean (double a, double b) {
    printf("%s\n", __func__);
    double m = (a + b) / 2.0;
    return m;
}

void print_line (int n) {
    printf("%s\n", __func__);
    for (int i = 0; i < n; i++) {
        printf("-");
    }
    printf("\n");
}

void try_change (int x) {
    printf("%s\n", __func__);
    x = 100;
    printf("x = %d\n", x);
}