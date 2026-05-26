// std::execution::sequenced_policy (std::execution::seq)
//   Algorytm wykonuje sie sekwencyjnie w jednym watku.
//
// std::execution::parallel_policy (std::execution::par)
//   Algorytm moze byc wykonany rownolegle w wielu watkach.
//   Operacje na roznych elementach moga sie wykonywac jednoczesnie.
//
// std::execution::parallel_unsequenced_policy (std::execution::par_unseq)
//   Algorytm moze byc wykonany rownolegle i wektorowo.
//   Operacje moga byc przeplatane w obrebie jednego watku (wektoryzacja).

#include <vector>
#include <algorithm>
#include <execution>
#include <numeric>
#include <iostream>
#include <chrono>

int main() {
    const size_t N = 10'000'000;
    std::vector<int> v(N);
    std::iota(v.begin(), v.end(), 1);

    // seq - sekwencyjnie
    auto t1 = std::chrono::high_resolution_clock::now();
    auto suma_seq = std::reduce(std::execution::seq, v.begin(), v.end(), 0LL);
    auto t2 = std::chrono::high_resolution_clock::now();

    // par - rownolegle
    auto t3 = std::chrono::high_resolution_clock::now();
    auto suma_par = std::reduce(std::execution::par, v.begin(), v.end(), 0LL);
    auto t4 = std::chrono::high_resolution_clock::now();

    // par_unseq - rownolegle + wektorowo
    auto t5 = std::chrono::high_resolution_clock::now();
    auto suma_par_unseq = std::reduce(std::execution::par_unseq, v.begin(), v.end(), 0LL);
    auto t6 = std::chrono::high_resolution_clock::now();

    std::cout << "seq: suma = " << suma_seq
              << ", czas = " << std::chrono::duration<double, std::milli>(t2 - t1).count() << " ms\n";
    std::cout << "par: suma = " << suma_par
              << ", czas = " << std::chrono::duration<double, std::milli>(t4 - t3).count() << " ms\n";
    std::cout << "par_unseq: suma = " << suma_par_unseq
              << ", czas = " << std::chrono::duration<double, std::milli>(t6 - t5).count() << " ms\n";

    return 0;
}
