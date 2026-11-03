#include <iostream>
#include <string>
using namespace std;
// Grandparent Class
class Grandparent {
protected:
 string familyName;
public:
 // Parameterized Constructor
 Grandparent(string fName) {
 familyName = fName;
 }
 void showGrandparent() {
 cout << "Family Name: " << familyName << endl;
 }
};
// Parent Class
class Parent : public Grandparent {
protected:
 string parentName;
public:
 // Parameterized Constructor
 Parent(string fName, string pName): Grandparent(fName) {
 parentName = pName;
 }
 void showParent() {
 cout << "Parent Name: " << parentName << endl;
 }
};
// Child Class
class Child : public Parent {
private:
 string childName;
public:
 // Parameterized Constructor
 Child(string fName, string pName, string cName) :
Parent(fName, pName) {
 childName = cName;
 }
 void showChild() {
 cout << "Child Name: " << childName << endl;
 }
};
int main() {
 Child obj("Khan", "Ahmed", "Ali");
 cout << endl;
 obj.showGrandparent();
 obj.showParent();
 obj.showChild();
 return 0;
}