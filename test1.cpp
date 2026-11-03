#include <iostream>
using namespace std;
// Parent 1
class Father {
public:
 void show() {
 cout << "I am the Father." << endl;
 }
};
// Parent 2
class Mother {
public:
 void show() {
 cout << "I am the Mother." << endl;
 }
};
// Child Class inheriting from both Father and Mother
class Child : public Father, public Mother {
public:
 void show() {
 cout << "I am the Child." << endl;
 }
};
int main() {
 Mother m1;
 m1.show(); 
 Father f1;
 f1.Father::show();
 Child c1;
 c1.Child::show(); 
 return 0;
}