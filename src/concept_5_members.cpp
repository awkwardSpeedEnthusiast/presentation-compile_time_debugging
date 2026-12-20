// Example : concept build-up, step 5 - member fields and aliases => the big concept
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++20
// Expect  : compiles
#include <concepts>
#include <cstddef>
#include <iostream>
#include <utility>

struct TemperatureSensor {
    using value_type = double;
    static constexpr const char* unit = "degC";
    int id = 0;
    void reset() {}
    void calibrate(std::size_t) {}
    double read() const { return 21.5; }
    bool operator==(const TemperatureSensor&) const = default;
};
std::ostream& operator<<(std::ostream& os, const TemperatureSensor& s) { return os << "T#" << s.id; }

//SLIDEBEGIN
template <typename T>
concept Sensor =
    std::default_initializable<T> &&
    std::equality_comparable<T> &&
    requires(T s, std::ostream& os, std::size_t samples) {
        { os << s } -> std::same_as<std::ostream&>;
        s.reset();
        s.calibrate(samples);
        { std::as_const(s).read() } -> std::floating_point;
        typename T::value_type;                         // member alias
        requires std::floating_point<typename T::value_type>;  // nested
        { std::as_const(s).id } -> std::convertible_to<int>;   // member field
        { T::unit } -> std::convertible_to<const char*>;       // static member
    };
//SLIDEEND

static_assert(Sensor<TemperatureSensor>);
int main() {}
