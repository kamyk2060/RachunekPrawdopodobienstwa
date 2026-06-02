#include <concepts>
#include <iostream>
#include <vector>

template <typename T>
class MyVector {
    std::vector<T> dane;
public:
    void push_back(const T& wartosc) requires std::copyable<T> {
        dane.push_back(wartosc);
    }
    std::size_t rozmiar() const { return dane.size(); }
};

struct NieKopiowalny {
    NieKopiowalny() = default;
    NieKopiowalny(const NieKopiowalny&) = delete; // usuniety konstruktor kopiujacy
};

int main() {
    MyVector<int> v1;
    v1.push_back(2020);
    v1.push_back(10);
    std::cout << "rozmiar v1: " << v1.rozmiar() << '\n';

    MyVector<NieKopiowalny> v2;
    //v2.push_back(NieKopiowalny()); // blad kompilacji - NieKopiowalny nie spelnia std::copyable
    return 0;
}
