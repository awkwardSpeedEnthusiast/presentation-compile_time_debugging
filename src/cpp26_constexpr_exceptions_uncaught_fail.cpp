// Example : an uncaught exception during constant evaluation is a compile error
// Compiler: GCC 16.2   (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26
// Expect  : compile error "uncaught exception of type ParseError" (exact wording: check!)
#include <cstddef>
#include <string_view>

struct ParseError {
    std::string_view message;
    std::size_t      position;
};

consteval int parse_digits(std::string_view text) {
    int value = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9')
            throw ParseError{"expected a digit", i};
        value = value * 10 + (text[i] - '0');
    }
    return value;
}

//SLIDEBEGIN
constexpr int year = parse_digits("20x6");   // ... otherwise: compile error, not terminate()
//SLIDEEND
int main() {}
