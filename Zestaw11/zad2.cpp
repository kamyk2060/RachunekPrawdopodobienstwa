#include <compare>
#include <concepts>
#include <iostream>
#include <string>
#include <vector>

struct Punkt {
    int x, y;
    auto operator<=>(const Punkt&) const = default;
};

struct Brak {
    int x; // brak operatora <=>, wiec koncept nie jest spelniony
};

int main() {
    std::cout << std::boolalpha;

    // wykonanie programu (runtime)
    std::cout << "three_way_comparable<int>: " << std::three_way_comparable<int> << '\n';
    std::cout << "three_way_comparable<double>: " << std::three_way_comparable<double> << '\n';
    std::cout << "three_way_comparable<Punkt>: " << std::three_way_comparable<Punkt> << '\n';
    std::cout << "three_way_comparable<Brak>: " << std::three_way_comparable<Brak> << "\n\n";

    // kompilacja (compile-time)
    static_assert(std::three_way_comparable<std::string>);
    if constexpr (std::three_way_comparable<std::vector<int>>)
        std::cout << "vector<int> spelnia koncept\n";

    // uzycie samego operatora <=>
    Punkt a{1, 2};
    Punkt b{1, 3};
    std::cout << "(a < b)  : " << (a < b) << '\n';
    std::cout << "(a == b) : " << (a == b) << '\n';
    return 0;
}
