#include "multiply.cuh"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>

static size_t round_up_32(size_t x) {
    return (x + 31) / 32 * 32;
}

void begining() {
    std::cout << "-----------------------\n"
              << "   ЛР №: 4\n"
              << "Группа: 6211\n"
              << "  Автор: Острицова Екатерина\n"
              << "-----------------------\n";
}

void set_matrix (const std::string& f, 
std::vector<std::vector<double>>& matrix) {
	std::ifstream file(f);
	std::string line;
	if (!file.is_open()) {
		throw std::runtime_error("Ошибка открытия файла " + f + "!");
	   }
	matrix.clear();
	while (std::getline(file,line)) {
		if(line.empty()) continue;
		std::stringstream s(line);
		double value;
		std::vector<double> row;
		while (s >> value) row.push_back(value);
		if (!row.empty()) matrix.push_back(row);
	}
}

bool can_multyply(const std::vector<std::vector<double>>& m1,
                  const std::vector<std::vector<double>>& m2) {
    if (m1.empty() || m2.empty())
        throw std::runtime_error("Матрицы нельзя перемножить");
    return m1[0].size() == m2.size();
}

std::vector<std::vector<double>>
multyply_matrix_cuda(const std::vector<std::vector<double>>& A,
                     const std::vector<std::vector<double>>& B) {
    size_t M = A.size();
    size_t K = A[0].size();
    size_t N = B[0].size();

    size_t Mp = round_up_32(M);
    size_t Kp = round_up_32(K);
    size_t Np = round_up_32(N);

    std::vector<double> flatA(Mp * Kp, 0.0);
    for (size_t i = 0; i < M; ++i)
        for (size_t j = 0; j < K; ++j)
            flatA[i * Kp + j] = A[i][j];

    std::vector<double> flatB(Kp * Np, 0.0);
    for (size_t i = 0; i < K; ++i)
        for (size_t j = 0; j < N; ++j)
            flatB[i * Np + j] = B[i][j];

    std::vector<double> flatC = 
		cuda_matrix_multiply(flatA, flatB, Mp, Kp, Np);

    std::vector<std::vector<double>> C(M, std::vector<double>(N));
    for (size_t i = 0; i < M; ++i)
        for (size_t j = 0; j < N; ++j)
            C[i][j] = flatC[i * Np + j];

    return C;
}

void write_matrix(const std::string& f,
                  const std::vector<std::vector<double>>& matrix) {
    std::ofstream file(f);
    if (!file.is_open())
        throw std::runtime_error("Ошибка открытия файла " + f + "!");
    for (const auto& row : matrix) {
        for (size_t t = 0; t < row.size(); ++t) {
            file << row[t];
            if (t + 1 < row.size()) file << ' ';
        }
        file << '\n';
    }
}