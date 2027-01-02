#include <cstdio>

int main () {
    int* p = new int(42); // dynamically allocate an integer and initialize it to 42
    printf("%d\n", *p); // print the value pointed to by p
    printf("%p\n", (void*)p); // print the address stored in p
    *p = 7;
    printf("%d\n", *p); // print the new value pointed to by p
    printf("%p\n", (void*)p); // print the address stored in p again
    delete p; // free the dynamically allocated memory
    p = nullptr; // set p to nullptr to avoid dangling pointer
    int* buf = new int[5]; // dynamically allocate an array of 5 integers
    int sum = 0;
    for (int i = 0; i < 5; ++i) {
        buf[i] = i * i; // initialize the array elements
        sum += buf[i];
    }
    printf("Sum: %d\n", sum);
    delete[] buf; // free the dynamically allocated array
    buf = nullptr; // set buf to nullptr to avoid dangling pointer
    return 0;
}