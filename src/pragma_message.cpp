// Example : non-fatal compile-time output
// Compiler: g++ or clang++
// Flags   : -std=c++17 -Wall -c
// Expect  : compiles; prints a note and a deprecation warning
#include <iostream>

//SLIDEBEGIN
#define FEATURE_FAST_PATH 0

#if !FEATURE_FAST_PATH
#pragma message("FEATURE_FAST_PATH is off - using the generic code path")
#endif

template <typename T>
[[deprecated("slow generic path instantiated for this T - add a specialization")]]
void process(const T&) { std::cout << "generic\n"; }

void process(int) { std::cout << "fast\n"; }

void caller() {
    process(1);      // silent
    process(2.5);    // warning: 'process<double>' is deprecated: slow generic path ...
}
//SLIDEEND

int main() { caller(); }
