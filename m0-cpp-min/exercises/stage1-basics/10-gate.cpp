#include <cstdio>
#include <vector>
#include <cmath>

void gate (std::vector<int> v);

struct Point {
    int x;
    int y;
};

void euclidean_distance (Point p1);

int main () {
    std::vector<int> v = {5, -3, 12, 0, 8, -7, 4, 15};
    gate(v);
    Point p1 = {3, 4}; Point p2 = {0, 0}; Point p3 = {-5, 12}; Point p4 = {8, -6};
    euclidean_distance(p1); euclidean_distance(p2); euclidean_distance(p3); euclidean_distance(p4);
    return 0;
}

int min_element (std::vector<int> v) {
    int min = v[0];
    for (int x: v) {
        if (x < min) {
            min = x;
        }
    }
    return min;
}

int max_element (std::vector<int> v) {
    int max = v[0];
    for (int x: v) {
        if (x > max) {
            max = x;
        }
    }
    return max;
}

int count_even (std::vector<int> v) {
    int count = 0;
    for (int x: v) {
        if (x % 2 == 0) {
            count++;
        }
    }
    return count;
}

int count_negative (std::vector<int> v) {
    int count = 0;
    for (int x: v) {
        if (x < 0) {
            count++;
        }
    }
    return count;
}

void gate (std::vector<int> v) {
    printf("vector size = %zu\n", v.size());
    int sum = 0;
    for (int x: v) {
        sum += x;    
}
    printf("sum = %d\n", sum);
    printf("mean = %.2f\n", static_cast<double>(sum) / v.size());
    printf("min = %d\n", min_element(v));
    printf("max = %d\n", max_element(v));
    printf("even count = %d\n", count_even(v));
    printf("negative count = %d\n", count_negative(v));
}

void euclidean_distance (Point p1) {
    double distance = std::sqrt(p1.x * p1.x + p1.y * p1.y);
    printf("Euclidean distance from origin to point (%d, %d) = %.2f\n", p1.x, p1.y, distance);
}