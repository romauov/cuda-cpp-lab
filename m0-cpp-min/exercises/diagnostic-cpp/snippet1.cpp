#include <iostream>
void f(int& x) { x += 1; }
void g(const int& x) { std::cout << x << "\n"; }
int main() {
    int a = 5;
    f(a); g(a);
    const int b = 10;
    // f(b);  // ← что будет, если раскомментировать?
    g(b);
}