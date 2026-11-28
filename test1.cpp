
#include <iostream>
#include <string>
using namespace std;

// Class 1: Subject
class Subject {
public:
    string subjectName;

    // Constructor
    Subject(string name) {
        subjectName = name;
    }

    // Display subject information
    void displaySubject() {
        cout << "Subject: " << subjectName << endl;
    }
};

// Class 2: Teacher
class Teacher {
private:
    string teacherName;
    Subject* subject;  // Unidirectional association

public:
    // Constructor
    Teacher(string name, Subject* sub) {
        teacherName = name;
        subject = nullptr;
        subject = sub;  // Assign the subject to the teacher
    }

    // Display teacher information
    void displayInfo() {
        cout << "Teacher: " << teacherName << endl;

        if (subject != nullptr) {
            subject->displaySubject();
        }
        else {
            cout << "No subject assigned." << endl;
        }
    }
};

// Main function
int main() {

    // Create Subject object
    Subject s("Mathematics");

    // Create Teacher object and assign the subject
    Teacher t("Miss Fatima", &s);

    // Display teacher and subject information
    t.displayInfo();

    return 0;
}
