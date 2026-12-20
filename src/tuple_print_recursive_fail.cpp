// Example : iterate over a tuple the C++17 way (recursion), one element is not printable
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++17
// Expect  : compile error; the "required from" chain grows with the element index
#include <cstddef>
#include <iostream>
#include <tuple>

//SLIDEBEGIN
void foo(int);
void foo(double);

template <std::size_t I = 0, typename... Ts>
void foo_all(const std::tuple<Ts...>& t) {
    if constexpr (I < sizeof...(Ts)) {
        foo(std::get<I>(t));
        foo_all<I + 1>(t);                  // recursion: one new instantiation per element
    }
}

struct Opaque {};

int main() {
    foo_all(std::tuple{1, 2.5, Opaque{}});  // 3rd element has no operator<<
}
//SLIDEEND
