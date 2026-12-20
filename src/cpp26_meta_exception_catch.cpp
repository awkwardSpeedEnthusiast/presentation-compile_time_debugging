// Example : catching std::meta::exception to turn a hard error into a fallback
// Compiler: GCC 16.2   (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26 -freflection
// Expect  : compiles
#include <meta>

void not_a_type();

//SLIDEBEGIN
consteval bool is_void_or_not_a_type(std::meta::info r) {
    try {
        return std::meta::is_void_type(r);
    } catch (const std::meta::exception&) {     // e.what() / e.from() describe the misuse
        return false;
    }
}

static_assert(is_void_or_not_a_type(^^void));
static_assert(!is_void_or_not_a_type(^^not_a_type));
//SLIDEEND
int main() {}
