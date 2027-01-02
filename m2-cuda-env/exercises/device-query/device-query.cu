#include <cstdio>
#include <cuda_runtime.h>

static bool check(cudaError_t err, const char* what) {
    if (err != cudaSuccess) {
        printf("%s failed: %s\n", what, cudaGetErrorString(err));
        return false;
    }
    return true;
}

int main () {
    int count = 0;
    if (!check(cudaGetDeviceCount(&count), "cudaGetDeviceCount")) return 1;

    printf("CUDA devices: %d\n", count);

    for (int i = 0; i < count; ++i) {
        cudaDeviceProp prop;
        if (!check(cudaGetDeviceProperties(&prop, i), "cudaGetDeviceProperties")) return 1;
        printf("    Device %d: %s\n", i, prop.name);
        printf("    compute capability: %d.%d\n", prop.major, prop.minor);
        printf("    SM count: %d\n", prop.multiProcessorCount);

        double gb = prop.totalGlobalMem / (1024.0 * 1024.0 * 1024.0);
        printf("    global memory: %.2f GB\n", gb);

        printf("    max threads per block: %d\n", prop.maxThreadsPerBlock);
        printf("    max threads per SM: %d\n", prop.maxThreadsPerMultiProcessor);
        printf("    shared memory per block: %zu bytes\n", prop.sharedMemPerBlock);
    }
    return 0;
}