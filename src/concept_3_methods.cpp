// Example : concept build-up, step 3 - methods and their arguments
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++20
// Expect  : compiles
#include <concepts>
#include <cstddef>
#include <iostream>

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
        s.reset();                  // method exists
        s.calibrate(samples);       // method accepts these arguments
    };
//SLIDEEND

static_assert(Sensor<TemperatureSensor>);
int main() {}
