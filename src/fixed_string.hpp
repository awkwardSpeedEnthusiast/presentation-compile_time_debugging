// Helper for building static_assert messages at compile time (C++26, P2741).
// A static_assert message may be any expression with constant .size() and .data(),
// but std::string is not usable (its heap buffer is gone after evaluation).
// => a small fixed-capacity string whose length is part of the type.
#pragma once
#include <cstddef>

#if __has_include(<meta>)
#include <meta>
#endif

//SLIDEBEGIN
template <std::size_t N>                          // N = number of characters
struct fixed_string {
    char buf[N + 1]{};
    constexpr fixed_string() = default;
    constexpr fixed_string(const char (&s)[N + 1]) {
        for (std::size_t i = 0; i <= N; ++i) buf[i] = s[i];
    }
    constexpr std::size_t  size() const { return N; }       // needed by static_assert
    constexpr const char*  data() const { return buf; }     // needed by static_assert
};
template <std::size_t N> fixed_string(const char (&)[N]) -> fixed_string<N - 1>;

template <std::size_t A, std::size_t B>
constexpr fixed_string<A + B> operator+(const fixed_string<A>& a, const fixed_string<B>& b) {
    fixed_string<A + B> r;
    for (std::size_t i = 0; i < A; ++i) r.buf[i] = a.buf[i];
    for (std::size_t i = 0; i < B; ++i) r.buf[A + i] = b.buf[i];
    return r;
}

constexpr std::size_t digits_of(unsigned long long v) {
    std::size_t n = 1;
    while (v >= 10) { v /= 10; ++n; }
    return n;
}
template <unsigned long long V>
constexpr auto number() {                          // compile-time integer -> text
    fixed_string<digits_of(V)> r;
    auto v = V;
    for (std::size_t i = digits_of(V); i-- > 0; v /= 10) r.buf[i] = char('0' + v % 10);
    return r;
}
//SLIDEEND

#if defined(__cpp_impl_reflection)
// reflection -> text (needs GCC 16: -std=c++26 -freflection)
namespace detail {
template <std::size_t N>
consteval fixed_string<N> copy_text(std::string_view sv) {
    fixed_string<N> r;
    for (std::size_t i = 0; i < N; ++i) r.buf[i] = sv[i];
    return r;
}
}
template <std::meta::info R>
consteval auto identifier() {
    constexpr auto sv = std::meta::identifier_of(R);
    return detail::copy_text<sv.size()>(sv);
}
template <std::meta::info R>
consteval auto display() {
    constexpr auto sv = std::meta::display_string_of(R);
    return detail::copy_text<sv.size()>(sv);
}
#endif
