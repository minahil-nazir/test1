#include<iostream>
#include<fstream>
using namespace std;
int main() {
    ofstream in("marks.bin", ios::binary);
    int marks = 35;
    in.write(reinterpret_cast<const char*>(&marks), sizeof(marks));
    in.close();
    
    return 0;
}


