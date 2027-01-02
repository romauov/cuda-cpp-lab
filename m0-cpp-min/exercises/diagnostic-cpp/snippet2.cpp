#include <iostream>
int main() {
    int* p = nullptr;
    // std::cout << *p;  // ← что будет, если раскомментировать?
    p = new int(42);
    std::cout << *p << " " << p << "\n";
    int arr[3] = {1, 2, 3};
    int* q = arr;
    std::cout << q[1] << " " << *(q + 2) << "\n";
    delete p;
}