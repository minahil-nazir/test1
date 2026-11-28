
#include <iostream>
#include <string>
using namespace std;
class parent {
public:
    string name;

    // Constructor
    parent(string n) {
        name = n;
    }

    // Function to teach
    void parenting() {
        cout << name << " is parenting." << endl;
    }
};

// Class 2: Student
class child {
public:
    string name;

    // Constructor
    child(string n) {
        name = n;
    }

    // Association: Student interacts with Teacher
    void growing(parent& p) {
        cout << name << " is growing." << endl;
        p.parenting();
    }
};

// Main function
int main() {


    parent p1("Essan");
parent  p2("Minahil");
    child c1("Issa");
    c1.growing(p1);
c1.growing(p2);
    return 0;
}

