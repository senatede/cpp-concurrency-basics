#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <thread>

std::pair<std::vector<std::vector<double>>, std::vector<double>> generate_data(const size_t n) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(1.0, 100.0);

    std::vector<std::vector<double>> matrix(n, std::vector<double>(n));
    std::vector<double> vec(n);

    for (size_t i = 0; i < n; ++i) {
        vec[i] = dis(gen);
        for (size_t j = 0; j < n; ++j)
            matrix[i][j] = dis(gen);
    }

    return std::make_pair(matrix, vec);
}

std::vector<double> multiply(const std::vector<std::vector<double>>& matrix, const std::vector<double>& vec, const size_t n) {
    std::vector<double> result(n, 0.0);

    for (size_t i = 0; i < n; ++i)
        for (size_t j = 0; j < n; ++j)
            result[i] += matrix[i][j] * vec[j];

    return result;
}

void multiply_worker(const std::vector<std::vector<double>>& matrix, const std::vector<double>& vec, std::vector<double>& result,
                     const size_t start_row, const size_t end_row, const size_t n) {

    for (size_t i = start_row; i < end_row; ++i) {
        for (size_t j = 0; j < n; ++j) {
            result[i] += matrix[i][j] * vec[j];
        }
    }
}

int main() {
    const auto ns = {50, 100, 500, 1000, 10000};
    const auto thread_ns = {4, 8, 16, 32, 64, 128};

    for (const size_t n : ns) {
        auto [matrix, vec] = generate_data(n);
        std::vector<double> result(n, 0.0);

        std::cout << "N=" << n << std::endl;

        auto start = std::chrono::high_resolution_clock::now();

        result = multiply(matrix, vec, n);

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        std::cout << "Time taken without using parallelization: " << duration.count() * 1000 << " miliseconds" << std::endl;

        for (const size_t num_threads : thread_ns) {
            std::fill(result.begin(), result.end(), 0.0);

            start = std::chrono::high_resolution_clock::now();

            std::vector<std::thread> threads;
            const size_t chunk_size = n / num_threads;

            for (int t = 0; t < num_threads; ++t) {
                size_t start_row = t * chunk_size;
                size_t end_row = (t + 1) * chunk_size;
                if (t == num_threads - 1) end_row = n;

                threads.emplace_back(multiply_worker, std::ref(matrix), std::ref(vec), std::ref(result), start_row, end_row, n);
            }

            for (auto& thread : threads) {
                thread.join();
            }

            end = std::chrono::high_resolution_clock::now();
            duration = end - start;
            std::cout << "Time taken with parallelization(" << num_threads << " threads): " << duration.count() * 1000 << " miliseconds" << std::endl;
        }

        std::cout << std::endl;
    }
    return 0;
}

