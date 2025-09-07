#include <iostream>
#include <memory>
#include <vector>

enum class Signal{TRUE,FALSE,UNDEFINED};
class Pin {
    public:
    Signal value = Signal::UNDEFINED;
};
class Component{
    public:
    virtual void evaluate() = 0;
    virtual ~Component() = default;
};


class ANDGATE: public Component {
    Pin* in1;
    Pin* in2;
    Pin* out;

public:
    ANDGATE(Pin* a, Pin* b, Pin* o) : in1(a), in2(b), out(o) {}

    void evaluate() override {
        if (in1->value == Signal::TRUE && in2->value == Signal::TRUE) {
            out->value = Signal::TRUE;
        } else {
            out->value = Signal::FALSE;
        }
    }
};



class ORGATE: public  Component {
     Pin* in1;
    Pin* in2;
    Pin* out;

    public:
    ORGATE(Pin* a,Pin* b , Pin* o): in1(a),in2(b),out(o) {}

    void evaluate() override {
        if (in1->value == Signal::TRUE || in2->value == Signal::TRUE) {
            out->value = Signal::TRUE;
        } else {
            out->value = Signal::FALSE;
        }
    }
};

class Circuit {
    std::vector<std::unique_ptr<Component>>components;
    public:
    void add(std::unique_ptr<Component>c){
        components.push_back(std::move(c));

    }
     void simulate() {
        for (auto& c : components) c->evaluate();
    }
};



int main() {
    // Define pins
    Pin a, b, out1, out2;

    // Take input from user
    int inA, inB;
    std::cout << "Enter input A (0 = FALSE, 1 = TRUE): ";
    std::cin >> inA;
    std::cout << "Enter input B (0 = FALSE, 1 = TRUE): ";
    std::cin >> inB;

    // Convert user input to Signal
    a.value = (inA == 1) ? Signal::TRUE : Signal::FALSE;
    b.value = (inB == 1) ? Signal::TRUE : Signal::FALSE;

    // Create circuit
    Circuit circuit;

    // Add gates
    circuit.add(std::make_unique<ANDGATE>(&a, &b, &out1));
    circuit.add(std::make_unique<ORGATE>(&a, &b, &out2));

    // Run simulation
    circuit.simulate();

    // Helper lambda to print signals
    auto printSignal = [](Signal s) {
        switch (s) {
            case Signal::TRUE: return "TRUE";
            case Signal::FALSE: return "FALSE";
            default: return "UNDEFINED";
        }
    };

    // Print results
    std::cout << "\nResults:\n";
    std::cout << "Input A: " << printSignal(a.value) << "\n";
    std::cout << "Input B: " << printSignal(b.value) << "\n";
    std::cout << "AND Output: " << printSignal(out1.value) << "\n";
    std::cout << "OR  Output: " << printSignal(out2.value) << "\n";

    return 0;
}
