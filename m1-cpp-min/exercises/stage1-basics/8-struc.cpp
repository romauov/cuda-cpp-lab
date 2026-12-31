#include <cstdio>
#include <vector>

struct Point {
    double x;
    double y;
};

double x_sum (std::vector<Point> points);

Point add_points (Point p1, Point p2) {
    Point result;
    result.x = p1.x + p2.x;
    result.y = p1.y + p2.y;
    return result;
}

void print_point (Point p) {
    printf("Point: (%.2f, %.2f)\n", p.x, p.y);
}

int main () {
    Point p1 = {1, 2};
    Point p2 = {3, 4};
    Point p3 = add_points(p1, p2);
    print_point(p3);
    std::vector<Point> points = {{1, 2}, {3, 4}, {5, 6}};
    printf("x sum = %.2f\n", x_sum(points));
    return 0;
}

double x_sum (std::vector<Point> points) {
    double sum = 0;
    for (Point p: points) {
        sum += p.x;
    }
    return sum;
}