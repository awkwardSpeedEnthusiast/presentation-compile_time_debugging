// Example : how "errors" in constant evaluation were signalled before C++26
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++20
// Expect  : compile error "call to non-'constexpr' function"; the reason is only a function NAME
//SLIDEBEGIN
void parse_error_expected_a_digit();          // declared, deliberately not constexpr

consteval int digit_value(char c) {
    if (c < '0' || c > '9')
        parse_error_expected_a_digit();       // the "diagnostic" is the function name
    return c - '0';
}

constexpr int d = digit_value('x');
//SLIDEEND
int main() {}
