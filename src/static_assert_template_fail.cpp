// Example : static_assert as "printf debugging" inside a template
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++17
// Expect  : compile error "RingBuffer<T>: T must be default constructible"
#include <array>
#include <cstddef>
#include <type_traits>

//SLIDEBEGIN
template <typename T, std::size_t N>
class RingBuffer {
    static_assert(std::is_default_constructible_v<T>,
                  "RingBuffer<T,N>: T must be default constructible");
    static_assert(N > 0 && (N & (N - 1)) == 0,
                  "RingBuffer<T,N>: N must be a power of two");
    std::array<T, N> data_{};
    // ...
};

struct Handle { explicit Handle(int) {} };   // no default constructor

RingBuffer<int, 8>    ok;      // fine
RingBuffer<Handle, 6> broken;  // two readable messages instead of a wall
//SLIDEEND

int main() {}
