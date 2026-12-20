// Example : defining, throwing and catching exceptions during constant evaluation (P3068)
// Compiler: GCC 16.2   (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26
// Expect  : compiles (the exception is caught inside constant evaluation)
#include <cstddef>
#include <string_view>

//SLIDEBEGIN
struct ParseError {                          // any type can be thrown
    std::string_view message;
    std::size_t      position;
};

consteval int parse_digits(std::string_view text) {
    int value = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9')
            throw ParseError{"expected a digit", i};   // legal in C++26
        value = value * 10 + (text[i] - '0');
    }
    return value;
}

consteval int parse_or(std::string_view text, int fallback) {
    try {
        return parse_digits(text);
    } catch (const ParseError&) {            // must be caught during constant evaluation ...
        return fallback;
    }
}

static_assert(parse_digits("2026") == 2026);
static_assert(parse_or("20x6", -1) == -1);
//SLIDEEND
int main() {}
