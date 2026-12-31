#include <cstdio>
#include <string>

void str_spec (const std::string s);

int main () {
    const std::string s = "Hello, CUDA!";
    str_spec(s);
    return 0;
}

void str_spec (const std::string s) {
    printf("string length = %zu\n", s.size());
    std::string s2 = s + " C++";
    printf("string + \" C++\" = %s\n", s2.c_str());
    printf("string by char:\n");
    for (char c: s){
        printf("  %c\n", c);
    }
}