// Example : pack indexing (P2662) - another recursion killer
// Compiler: GCC >= 15 / clang >= 19 (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26
// Expect  : compiles
#include <cstddef>
#include <type_traits>

//SLIDEBEGIN
template <std::size_t I, typename... Ts>
using nth_type = Ts...[I];                         // was: recursive tuple_element-like helper

template <std::size_t I, typename... Ts>
constexpr decltype(auto) nth_arg(Ts&&... args) {
    return (args...[I]);                           // was: recursion or std::get(std::forward_as_tuple)
}

static_assert(std::is_same_v<nth_type<1, int, double, char>, double>);
//SLIDEEND

int main() {}
