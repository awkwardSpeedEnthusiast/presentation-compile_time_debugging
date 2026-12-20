// Example : C++23 (P2593, applied as DR to C++20 by most compilers)
//           static_assert(false, ...) in a discarded branch is fine now
// Compiler: g++ >= 13 or clang++ >= 17
// Flags   : -std=c++23
// Expect  : compile error "to_text: unsupported type"
#include <string>
#include <type_traits>

//SLIDEBEGIN
template <typename T>
std::string to_text(const T& value) {
    if constexpr (std::is_arithmetic_v<T>)
        return std::to_string(value);
    else
        static_assert(false, "to_text: unsupported type");   // no helper needed
}
//SLIDEEND

struct Opaque {};

int main() {
    to_text(42);
    to_text(Opaque{});
}
