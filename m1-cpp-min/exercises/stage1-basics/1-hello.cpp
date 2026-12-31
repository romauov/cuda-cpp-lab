#include <cstdio>
#include <string>

int main () {
    std::string course = "CUDA C++ Lab";
    int fig = 67;
    float ratio = 13.50;
    printf("%s\n%d\n%.2f\n", course.c_str(), fig, ratio);
    return 0;
}
