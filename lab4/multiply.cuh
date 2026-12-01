#pragma once
#include <vector>
#include <cstddef>

std::vector<double> cuda_matrix_multiply(
    const std::vector<double>& A,
    const std::vector<double>& B,
    size_t M, size_t K, size_t N);