#include <iostream>
using namespace std;
class Vehicle {
    private:
    string name;
    int model;
    public:
    Vehicle(string n, int m) {
        name = n;
        model = m;
    }
    void display() {
        cout << "Vehicle Name: " << name << ", Model: " << model << endl;
    }
};
    class Car {
        private:
        string name;
        Vehicle * vechicle;
        public:
        Car(string n) {
            name = n;
            vechicle = nullptr;
        }
void assignVehicle(Vehicle * v) {
            vechicle = v;
        }
        void display() {
            cout << "Car Name: " << name << endl;
            if (vechicle != nullptr) {
                vechicle->display();
            } else {
                cout << "No vehicle assigned." << endl;
            }
        }
    };
    int main(){
        Vehicle v("Toyota", 2020);
        Car c("Corolla");
        c.assignVehicle(&v);
        c.display();
        return 0;

    }
