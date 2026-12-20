// Example : reflection inside a static_assert message - name the offending member
// Compiler: GCC 16.2   (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26 -freflection
// Expect  : compile error "Serializer: member 'handle' of Config has non-arithmetic type"
#include <meta>
#include <type_traits>
#include "fixed_string.hpp"

//SLIDEBEGIN
template <typename T>
void check_serializable() {
    template for (constexpr auto member : std::define_static_array(
                      std::meta::nonstatic_data_members_of(
                          ^^T, std::meta::access_context::unchecked()))) {
        using Member = [:std::meta::type_of(member):];
        static_assert(std::is_arithmetic_v<Member>,
                      fixed_string{"Serializer: member '"} + identifier<member>()
                    + fixed_string{"' of "} + display<^^T>()
                    + fixed_string{" has non-arithmetic type "} + display<^^Member>());
    }
}

struct Config { int retries; double timeout; const char* handle; };

void use() { check_serializable<Config>(); }
//SLIDEEND

int main() {}
