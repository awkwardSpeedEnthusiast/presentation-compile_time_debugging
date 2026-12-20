// Benchmark: build a std::tuple<integral_constant<0>, ..., integral_constant<N-1>> recursively
// Compiler: g++ or clang++
// Flags   : -ftime-report -fmem-report -std=c++17 -DN=20 -fsyntax-only      (try N = 10, 20, 40, 60)
// Measure : /usr/bin/time -f "%es %MKB" g++ -std=c++17 -DN=40 -fsyntax-only bench_recursive.cpp
#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

#ifndef N
#define N 20
#endif

//SLIDEBEGIN
template <std::size_t Count>
struct Gen {
    using type = decltype(std::tuple_cat(
        std::declval<typename Gen<Count - 1>::type>(),
        std::declval<std::tuple<std::integral_constant<std::size_t, Count - 1>>>()));
};
template <>
struct Gen<0> { using type = std::tuple<>; };

using Result = Gen<N>::type;   // N nested instantiations, each one builds a longer tuple
//SLIDEEND

static_assert(std::tuple_size_v<Result> == N);
int main() {}
