// Wybrane algorytmy: sort, transform, count_if, find_if, reduce

#include <vector>
#include <algorithm>
#include <execution>
#include <numeric>
#include <iostream>
#include <chrono>
#include <cmath>

int main() {
    const size_t N = 10'000'000;

    std::vector<double> dane(N);
    for (size_t i = 0; i < N; i++) dane[i] = i * 0.5;

    // 1. sort
    auto v1 = dane, v2 = dane;

    auto t1 = std::chrono::high_resolution_clock::now();
    std::sort(std::execution::seq, v1.begin(), v1.end());
    auto t2 = std::chrono::high_resolution_clock::now();
    std::sort(std::execution::par, v2.begin(), v2.end());
    auto t3 = std::chrono::high_resolution_clock::now();

    double seq_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
    double par_ms = std::chrono::duration<double, std::milli>(t3 - t2).count();
    std::cout << "sort: seq = " << seq_ms << " ms, par = " << par_ms << " ms\n";

    // 2. transform 
    std::vector<double> out(N);

    t1 = std::chrono::high_resolution_clock::now();
    std::transform(std::execution::seq, dane.begin(), dane.end(), out.begin(),
        [](double x) { return std::sin(x) * std::cos(x) + std::sqrt(x); });
    t2 = std::chrono::high_resolution_clock::now();
    std::transform(std::execution::par, dane.begin(), dane.end(), out.begin(),
        [](double x) { return std::sin(x) * std::cos(x) + std::sqrt(x); });
    t3 = std::chrono::high_resolution_clock::now();

    seq_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
    par_ms = std::chrono::duration<double, std::milli>(t3 - t2).count();
    std::cout << "transform: seq = " << seq_ms << " ms, par = " << par_ms << " ms\n";

    // 3. count_if
    t1 = std::chrono::high_resolution_clock::now();
    auto c1 = std::count_if(std::execution::seq, dane.begin(), dane.end(),
        [](double x) { return x > 500.0; });
    t2 = std::chrono::high_resolution_clock::now();
    auto c2 = std::count_if(std::execution::par, dane.begin(), dane.end(),
        [](double x) { return x > 500.0; });
    t3 = std::chrono::high_resolution_clock::now();

    seq_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
    par_ms = std::chrono::duration<double, std::milli>(t3 - t2).count();
    std::cout << "count_if: seq = " << seq_ms << " ms, par = " << par_ms
              << " ms  (c=" << c1 << "/" << c2 << ")\n";

    // 4. find_if
    t1 = std::chrono::high_resolution_clock::now();
    std::find_if(std::execution::seq, dane.begin(), dane.end(),
        [](double x) { return std::sin(x) > 0.9999; });
    t2 = std::chrono::high_resolution_clock::now();
    std::find_if(std::execution::par, dane.begin(), dane.end(),
        [](double x) { return std::sin(x) > 0.9999; });
    t3 = std::chrono::high_resolution_clock::now();

    seq_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
    par_ms = std::chrono::duration<double, std::milli>(t3 - t2).count();
    std::cout << "find_if: seq = " << seq_ms << " ms, par = " << par_ms << " ms\n";

    // 5. reduce
    t1 = std::chrono::high_resolution_clock::now();
    double s1 = std::reduce(std::execution::seq, dane.begin(), dane.end(), 0.0);
    t2 = std::chrono::high_resolution_clock::now();
    double s2 = std::reduce(std::execution::par, dane.begin(), dane.end(), 0.0);
    t3 = std::chrono::high_resolution_clock::now();

    seq_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
    par_ms = std::chrono::duration<double, std::milli>(t3 - t2).count();
    std::cout << "reduce: seq = " << seq_ms << " ms, par = " << par_ms
              << " ms  (s=" << s1 << "/" << s2 << ")\n";

    return 0;
}