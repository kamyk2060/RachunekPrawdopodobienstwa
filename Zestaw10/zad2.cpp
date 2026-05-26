#include <vector>
#include <algorithm>
#include <execution>
#include <numeric>
#include <mutex>
#include <iostream>
#include <chrono>

int main() {
    const size_t N = 10'000'000;

    std::vector<int> vec(N);
    std::iota(vec.begin(), vec.end(), 0);

    // wersja rownolegla z lock_guard
    std::vector<int> output_par;
    std::mutex m;

    auto t1 = std::chrono::high_resolution_clock::now();
    std::for_each(std::execution::par, vec.begin(), vec.end(),
        [&output_par, &m](int& elem) {
            if (elem % 2 == 0) {
                std::lock_guard<std::mutex> lg(m);
                output_par.push_back(elem);
            }
        });
    auto t2 = std::chrono::high_resolution_clock::now();

    // wersja sekwencyjna
    std::vector<int> output_seq;

    auto t3 = std::chrono::high_resolution_clock::now();
    std::for_each(std::execution::seq, vec.begin(), vec.end(),
        [&output_seq](int& elem) {
            if (elem % 2 == 0) {
                output_seq.push_back(elem);
            }
        });
    auto t4 = std::chrono::high_resolution_clock::now();

    std::cout << "par + mutex: rozmiar = " << output_par.size()
              << ", czas = " << std::chrono::duration<double, std::milli>(t2 - t1).count() << " ms\n";
    std::cout << "seq: rozmiar = " << output_seq.size()
              << ", czas = " << std::chrono::duration<double, std::milli>(t4 - t3).count() << " ms\n";


    return 0;
}
