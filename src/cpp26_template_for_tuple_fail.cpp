// Example : the same task with C++26 "template for" (expansion statement, P1306)
// Compiler: GCC 16.2   (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26
// Expect  : compile error; message points into "template for" iteration 3
#include <iostream>
#include <tuple>

//SLIDEBEGIN

void foo(int);
void foo(double);

template <typename... Ts>
void foo_all(const std::tuple<Ts...>& t) {
    template for (const auto& element : t) {      // one body, N expansions
        foo(element);
    }
}

struct Opaque {};

int main() {
    foo_all(std::tuple{1, 2.5, Opaque{}});      // 3rd element has no operator<<
}
//SLIDEEND
