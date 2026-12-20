// Example : C++26 static_assert with a computed message (P2741 user-generated messages)
// Compiler: g++ >= 14 or clang++ >= 17 (message logic checked on g++ 13.3, the static_assert itself UNVERIFIED)
// Flags   : -std=c++26 (g++ 14/15: -std=c++2c)
// Expect  : compile error "Packet<T>: sizeof(T) must be <= 16, but is 64"
#include <array>
#include "fixed_string.hpp"

//SLIDEBEGIN
template <typename T>
struct Packet {
    static_assert(sizeof(T) <= 16,
                  fixed_string{"Packet<T>: sizeof(T) must be <= 16, but is "}
                      + number<sizeof(T)>());          // message built at compile time
    T payload;
};

Packet<int>                  fine;
Packet<std::array<char, 64> > too_big;
//SLIDEEND

int main() {}
