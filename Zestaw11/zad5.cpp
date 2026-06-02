#include <concepts>
#include <iostream>

template <typename T>
struct Pojemnik {
    Pojemnik() { std::cout << "Pojemnik<T> (ogolny)\n"; }
};

template <std::regular Reg>
struct Pojemnik<Reg> {
    Pojemnik() { std::cout << "Pojemnik<std::regular> (specjalizacja)\n"; }
};

int main() {
    Pojemnik<int>  p1;  // int jest regular  -> specjalizacja
    Pojemnik<int&> p2;  // referencja nie jest regular -> wersja ogolna
    return 0;
}
