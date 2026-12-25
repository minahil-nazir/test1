
#include <iostream>
#include <string>
using namespace std;

class Child;  // Forward declaration

// Father class
class Father {
public:
    string name;
    Child* child;

    Father(string n) {
        name = n;
        child = nullptr;
    }

    void setChild(Child* c) {
        child = c;
    }

    void displayinfo();
};

// Child class
class Child {
public:
    string name;
    Father* father;

    Child(string n) {
        name = n;
        father = nullptr;
    }

    void setFather(Father* f) {
        father = f;
    }

    void display();
};

// Function definitions after both classes

void Father::displayinfo() {
    cout << "Father's name: " << name << endl;

    if (child != nullptr) {
        cout << "Child's name: " << child->name << endl;
    }
}

void Child::display() {
    cout << "Child's name: " << name << endl;

    if (father != nullptr) {
        cout << "Father's name: " << father->name << endl;
    }
}

// Main function
int main() {

    Father f("Mr. Ahmed");
    Child c("Ali");

    // Establish bidirectional association
    f.setChild(&c);
    c.setFather(&f);

    // Display information
    f.displayinfo();
    cout << endl;

    c.display();

    return 0;
}
