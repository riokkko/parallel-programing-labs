#include "multiply.cuh"
#include <cuda_runtime.h>

__global__ void matmul_kernel(const double* A, const double* B, double* C,
                              size_t M, size_t K, size_t N) {
    size_t row = blockIdx.y * blockDim.y + threadIdx.y;
    size_t col = blockIdx.x * blockDim.x + threadIdx.x;
    double sum = 0.0;
    for (size_t k = 0; k < K; ++k)
        sum += A[row * K + k] * B[k * N + col];
    C[row * N + col] = sum;
}

std::vector<double> cuda_matrix_multiply(
    const std::vector<double>& A,
    const std::vector<double>& B,
    size_t M, size_t K, size_t N) {
    size_t bytesA = M * K * sizeof(double);
    size_t bytesB = K * N * sizeof(double);
    size_t bytesC = M * N * sizeof(double);

    double *d_A, *d_B, *d_C;
    cudaMalloc(&d_A, bytesA);
    cudaMalloc(&d_B, bytesB);
    cudaMalloc(&d_C, bytesC);
    cudaMemcpy(d_A, A.data(), bytesA, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B.data(), bytesB, cudaMemcpyHostToDevice);

    dim3 block(32, 32);
    dim3 grid(N / 32, M / 32);
    matmul_kernel<<<grid, block>>>(d_A, d_B, d_C, M, K, N);

    std::vector<double> C(M * N);
    cudaMemcpy(C.data(), d_C, bytesC, cudaMemcpyDeviceToHost);
    cudaFree(d_A); cudaFree(d_B); cudaFree(d_C);
    return C;
}