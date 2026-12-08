
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

class Student
{
private:
    string name;
    float cgpa;

public:

    // Constructor
    Student(string n = "", float c = 0.0f)
    {
        name = n;
        cgpa = c;
    }

    // Display student information
    void display() const
    {
        cout << "Name: " << name << endl;
        cout << "CGPA: " << cgpa << endl;
    }

    // Save object state into file
    void saveToFile() const
    {
        ofstream file("student.txt");

        if (!file)
        {
            throw runtime_error("Cannot open file for writing");
        }

        file << name << endl;
        file << cgpa << endl;

        if (!file)
        {
            throw runtime_error("Error while writing file");
        }

        file.close();

        if (!file)
        {
            throw runtime_error("Error while closing file");
        }

        cout << "Student record saved!" << endl;
    }

    // Restore object state from file
    void loadFromFile()
    {
        ifstream file("student.txt");

        if (!file)
        {
            throw runtime_error("Cannot open file for reading");
        }

        string savedName;
        float savedCgpa;

        if (!getline(file, savedName) || !(file >> savedCgpa))
        {
            throw runtime_error("Invalid student file");
        }

        // Restore values into object
        name = savedName;
        cgpa = savedCgpa;

        cout << "Student record loaded!" << endl;
    }
};

int main()
{
    try
    {
        // Create original Student object
        Student s1("Ali", 3.65);

        // Save original object's data
        s1.saveToFile();

        // Create another empty Student object
        Student s2;

        // Restore saved data into s2
        s2.loadFromFile();

        // Display restored student record
        cout << "\nRestored Student Record:\n";

        s2.display();
    }

    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}








