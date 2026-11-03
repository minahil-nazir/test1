#include <iostream>
using namespace std;
int main() {
 int cube[2][2][2] = {
 { {1, 2}, {3, 4} }, // Layer 1
 { {5, 6}, {7, 8} } // Layer 2
 };
 // Accessing elements
 cout << "Element at Layer 2, Row 1, Col 2: " <<
cube[1][0][1] << endl;
 return 0;
}







