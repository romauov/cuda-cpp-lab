#include <iostream>
#include <memory>
struct S {
    S()  { std::cout << "ctor\n"; }
    ~S() { std::cout << "dtor\n"; }
};
int main() {
    {
        auto up = std::make_unique<S>();
        std::cout << "in scope\n";
    }
    std::cout << "after scope\n";
}