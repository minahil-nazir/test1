#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main(){
    ifstream inFile("test1.text");
    string line;
    while(getline(inFile, line)){
        cout << line << endl;
    }
    inFile.close();
    return 0;
}





