// Example : the standard library already throws during constant evaluation:
//           std::meta::exception from a reflection query on the wrong kind of reflection
// Compiler: GCC 16.2   (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26 -freflection
// Expect  : compile error "uncaught exception of type std::meta::exception" plus what()
#include <meta>

void not_a_type();

//SLIDEBEGIN
constexpr bool b = std::meta::is_void_type(^^not_a_type);   // ^^not_a_type is a function!
//SLIDEEND

int main() {}
