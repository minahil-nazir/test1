#include <iostream>
using namespace std;

class Student {
private:
    double grade;

public:
    Student(double g) { grade = g; }

    void displayOldGrade() {
        cout << "Student's old Grade: " << grade << "%" << endl;
    }

    void updateGrade() {
        double newGrade;
        cout << "Enter new grade: ";
        cin >> newGrade;

        // if-else condition within function
        if (newGrade >= 0 && newGrade <= 100) {
            grade = newGrade;
            cout << "Grade updated successfully!" << endl;
        } else {
            cout << "Invalid grade! Grade remains unchanged." << endl;
        }
    }

    void displayNewGrade() {
        cout << "Student's new Grade: " << grade << "%" << endl;
    }
};

int main() {
    Student s1(95.5);
    s1.displayOldGrade();
    s1.updateGrade();
    s1.displayNewGrade();
}
 





