#include <iostream>
using namespace std;

// Interface
class IDevice {
public:
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
};

// Fan class
class Fan : public IDevice {
public:
    void turnOn() override {
        cout << "Fan is rotating" << endl;
    }

    void turnOff() override {
        cout << "Fan is stopped" << endl;
    }
};

// Light class
class Light : public IDevice {
public:
    void turnOn() override {
        cout << "Light is glowing" << endl;
    }

    void turnOff() override {
        cout << "Light is switched off" << endl;
    }
};

int main() {

    Fan f;
    Light l;

    f.turnOn();
    f.turnOff();

    l.turnOn();
    l.turnOff();

    return 0;
}





