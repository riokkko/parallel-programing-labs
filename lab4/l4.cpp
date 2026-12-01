#include <iostream>
#include <vector>
#include <chrono>
#include <exception>

void begining();
void set_matrix(const std::string& f,
                std::vector<std::vector<double>>& matrix);
bool can_multyply(const std::vector<std::vector<double>>& m1,
                  const std::vector<std::vector<double>>& m2);
std::vector<std::vector<double>>
multyply_matrix_cuda(const std::vector<std::vector<double>>& A,
                     const std::vector<std::vector<double>>& B);
void write_matrix(const std::string& f,
                  const std::vector<std::vector<double>>& matrix);

int main(int argc, char** argv) {
    begining();
    if (argc != 4) {
        std::cout << "Использование: " << argv[0] << " A.txt B.txt C.txt\n";
        return 1;
    }
    try {
        std::vector<std::vector<double>> A, B;
        set_matrix(argv[1], A);
        set_matrix(argv[2], B);
        can_multyply(A, B);

        auto t1 = std::chrono::high_resolution_clock::now();
        auto C = multyply_matrix_cuda(A, B);
        auto t2 = std::chrono::high_resolution_clock::now();

        double ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
        size_t n = A.size();
        long long ops = 2LL * n * n * n;

        write_matrix(argv[3], C);
        std::cout << "N = " << n << "\n"
                  << "Время = " << ms << " мс\n"
                  << "Объём задачи = " << ops << " операций\n"
                  << "Время на операцию = " << (ms * 1e6 / ops) << " нс\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}