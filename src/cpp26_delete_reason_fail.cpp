// Example : =delete("reason") (P2573) - the reason shows up in the error message
// Compiler: GCC >= 15 (UNVERIFIED in the authoring sandbox - verify!)
// Flags   : -std=c++26
// Expect  : two errors "use of deleted function ...: <reason>"
//SLIDEBEGIN
struct Sensor {
    Sensor() = default;
    Sensor(Sensor&&) = default;
    Sensor(const Sensor&) =
        delete("a Sensor owns a hardware handle - move it or share it via std::shared_ptr");

    void set_rate(double hz);
    void set_rate(int) =
        delete("pass the rate in Hz as double; int used to mean milliseconds");
};

int main() {
    Sensor a;
    Sensor b = a;       // error: reason is printed
    a.set_rate(50);     // error: reason is printed
}
//SLIDEEND
