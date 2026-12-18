#include<iostream>
#include<fstream>
using namespace std;
int main() {
    int marks = 35;
    ofstream out("marks.txt");
    out << marks;
    out.close();
    cout << "Marks written to file successfully." << endl;
    return 0;
}


