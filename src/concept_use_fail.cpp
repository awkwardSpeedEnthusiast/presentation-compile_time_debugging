// Example : using the big concept with a type that does not satisfy it
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++20
// Expect  : compile error "constraints not satisfied" naming the failed requirements
#include <concepts>
#include <cstddef>
#include <iostream>
#include <utility>

template <typename T>
concept Sensor =
    std::default_initializable<T> &&
    std::equality_comparable<T> &&
    requires(T s, std::ostream& os, std::size_t samples) {
        { os << s } -> std::same_as<std::ostream&>;
        s.reset();
        s.calibrate(samples);
        { std::as_const(s).read() } -> std::floating_point;
        typename T::value_type;
        requires std::floating_point<typename T::value_type>;
        { std::as_const(s).id } -> std::convertible_to<int>;
        { T::unit } -> std::convertible_to<const char*>;
    };

//SLIDEBEGIN
template <Sensor S>
void log_reading(S& sensor) { std::cout << sensor << ": " << sensor.read() << '\n'; }

struct BrokenSensor {                // looks like a sensor, but ...
    using value_type = int;          // not floating point
    int id = 0;
    int read() const { return 1; }   // wrong return type
    bool operator==(const BrokenSensor&) const = default;
};                                   // no reset(), no calibrate(), no operator<<

int main() {
    BrokenSensor b;
    log_reading(b);
}
//SLIDEEND
