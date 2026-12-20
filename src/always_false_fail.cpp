// Example : always_false<T> - a static_assert that only fires on instantiation
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++17
// Expect  : compile error "to_text: unsupported type"
#include <string>
#include <type_traits>

//SLIDEBEGIN
template <typename T> inline constexpr bool always_false_v = false;

template <typename T>
std::string to_text(const T& value) {
    if constexpr (std::is_arithmetic_v<T>)
        return std::to_string(value);
    else if constexpr (std::is_convertible_v<T, std::string>)
        return value;
    else
        static_assert(always_false_v<T>, "to_text: unsupported type");
}

struct Opaque {};
//SLIDEEND

int main() {
    to_text(42);
    to_text("hi");
    to_text(Opaque{});
}
