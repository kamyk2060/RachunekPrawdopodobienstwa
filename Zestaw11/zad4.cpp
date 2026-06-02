#include <concepts>
#include <iostream>
#include <string>

void przetworz(auto t) {
    std::cout << "auto: " << t << '\n';
}

void przetworz(std::integral auto t) {
    std::cout << "integral: " << t << '\n';
}

void przetworz(std::floating_point auto t) {
    std::cout << "floating_point: " << t << '\n';
}

int main() {
    przetworz(2020);                  
    przetworz(3.14);                  
    przetworz(std::string{"tekst"});  
    return 0;
}
