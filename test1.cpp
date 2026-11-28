#include <iostream>
using namespace std;

class Instructor {
public:
    virtual void conductExam() {
        cout << "Conducting a general exam" << endl;
    }
};

class ProgrammingInstructor : public Instructor {
public:
    void conductExam() override {
        cout << "Conducting a programming exam" << endl;
    }
};

int main() {
    ProgrammingInstructor p;
    p.conductExam();

    return 0;
}

