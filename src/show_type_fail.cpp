// Example : print a deduced type by (ab)using an incomplete type
// Compiler: g++ or clang++
// Flags   : -std=c++17
// Expect  : compile error naming the deduced type
#include <map>
#include <string>
#include <vector>

//SLIDEBEGIN
template <typename...>
struct show_type;                 // declared, never defined

int main() {
    std::map<std::string, std::vector<int>> m{{"a", {1, 2}}};
    for (const auto& [key, value] : m) {
        show_type<decltype(key), decltype(value)> t;   // error shows both types
    }
}
//SLIDEEND
