#include <cstdio>

const char* grade (int x) {
    if (x >= 90) {
        return "A";
    } else if (x >= 75) {
        return "B";
    } else if (x >= 60) {
        return "C";
    } else {
        return "F";
    }
}

int main () {
    printf("%s\n", grade(90));
    printf("%s\n", grade(60));
    printf("%s\n", grade(59));
    return 0;
}
