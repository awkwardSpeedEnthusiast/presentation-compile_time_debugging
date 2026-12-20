// Benchmark: same job without recursive type construction (C++26)
// Compiler: GCC 16.2   (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26 -DN=20 -fsyntax-only -freflection     (try N = 10, 20, 40, 60, 500)
// Measure : /usr/bin/time -f "%es %MKB" g++ -std=c++26 -DN=40 -fsyntax-only bench_template_for.cpp
#include <array>
#include <cstddef>
#include <tuple>
#include <ranges>
#include <meta>

#ifndef N
#define N 20
#endif

//SLIDEBEGIN
consteval std::size_t sum_of_indices() {
    std::size_t sum = 0;
    template for (constexpr std::size_t I : std::define_static_array(std::views::iota(size_t{0}, size_t{N})))
        sum += I;                             // N expansions of ONE body, no new types
    return sum;
}
//SLIDEEND

#include <utility>
static_assert(sum_of_indices() == N * (N - 1) / 2);
int main() {}
