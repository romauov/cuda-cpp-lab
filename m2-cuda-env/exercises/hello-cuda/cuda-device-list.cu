#include <cstdio>
#include <cuda_runtime.h>

static bool check(cudaError_t err, const char* what) {
    if (err != cudaSuccess) {
        printf("%s failed: %s\n", what, cudaGetErrorString(err));
        return false;
    }
    return true;
}

int main() {
    int count = 0;
    if (!check(cudaGetDeviceCount(&count), "cudaGetDeviceCount")) return 1;

    printf("CUDA devices: %d\n", count);

    for (int i = 0; i < count; ++i) {
        cudaDeviceProp prop;
        if (!check(cudaGetDeviceProperties(&prop, i), "cudaGetDeviceProperties")) return 1;
        printf("Device %d: %s\n", i, prop.name);
    }
    return 0;
}