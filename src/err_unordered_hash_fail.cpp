// Example : the classic "wall of text" - unordered container without std::hash
// Compiler: g++ >= 11 or clang++ >= 14
// Flags   : -std=c++17
// Expect  : compile error, > 150 lines (g++ 13.3), mostly inside <bits/hashtable*.h>
#include <string>
#include <unordered_set>

//SLIDEBEGIN
struct Employee {
    std::string name;
    int         id;
};

int main() {
    std::unordered_set<Employee> staff;   // no std::hash<Employee>
    staff.insert(Employee{"Ada", 1});
}
//SLIDEEND
