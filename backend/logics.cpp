#include<iostream>
#include<memory>
#include<vector>

enum class Signal{FALSE, TRUE, UNDEFINED};

class Pin{
    public:
    Signal value = Signal::UNDEFINED;
};

class Logics{
    public:
    virtual void evaluate() = 0;
    virtual ~Logics() = default;
};

class XOR: public Logics{
    Pin* in1;
    Pin* in2;
    Pin* out;
    public:
    XOR(Pin* a, Pin* b, Pin* c) : in1(a), in2(b), out(c){}
    void evaluate() override{
        if(in1->value == Signal::TRUE && in2->value == Signal::TRUE || in1->value == Signal::FALSE && in2->value == Signal::FALSE){
            out->value = Signal::FALSE;
        }
        else{
            out->value = Signal::TRUE;
        }
    }
};

class XNOR:public Logics{
    Pin* in1;
    Pin* in2;
    Pin* out;
    public:
    XNOR(Pin* a, Pin* b, Pin* c) : in1(a), in2(b), out(c){}
    void evaluate() override{
        if(in1->value == Signal::TRUE && in2->value == Signal::TRUE || in1->value == Signal::FALSE && in2->value == Signal::FALSE){
            out->value = Signal::TRUE;
        }
        else{
            out->value = Signal::FALSE;
        }
    }
};
class Circuit{
    std::vector<std::unique_ptr<Logics>> components;
    public:
    void add(std::unique_ptr<Logics> a){
        components.push_back(std::move(a));
    }
    void simulate(){
        for(auto& it: components)  it->evaluate();
    }
};

int main(){
    Pin a, b , op1, op2;
    
    int in1, in2;
    std::cout<<"enter in1 (0:FALSE, 1:TRUE): ";
    std::cin>>in1;
    std::cout<<"enter in2 (0:FALSE, 1:TRUE): ";
    std::cin>>in2;

    a.value= (in1==1)? Signal::TRUE : Signal::FALSE;
    b.value= (in2==1)? Signal::TRUE : Signal::FALSE;
    
    Circuit circuit;
    circuit.add(std::make_unique<XOR>(&a, &b, &op1));
    circuit.add(std::make_unique<XNOR>(&a , &b, &op2));

    circuit.simulate();

    auto signaloutput= [](Signal s) {
        switch (s) {
            case Signal::TRUE: return "TRUE";
            case Signal::FALSE: return "FALSE";
            default: return "UNDEFINED";
        }
    };

    std::cout<<"\nRESULTS:\n";
    std::cout<<"Input 1:"<<signaloutput(a.value)<<"\n";
    std::cout<<"Input 2:"<<signaloutput(b.value)<<"\n";
    std::cout<<"XOR Output:"<<signaloutput(op1.value)<<"\n";
    std::cout<<"XNOR Output:"<<signaloutput(op2.value)<<"\n";

    return 0;
}