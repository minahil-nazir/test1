
#include <iostream>
#include <stdexcept>
using namespace std;
int main (){
    int balance=5000;
    int withdrawal=6000;
    try{
        if(withdrawal>balance){
            throw runtime_error("Insufficient balance");
        }
        balance = balance-withdrawal;
        cout<<"withdrawal successful"<<endl;
    }
    catch (const runtime_error& e){
        cout<<"error: "<<e.what()<<endl;
    }
    cout <<"remaining balance: "<<balance<<endl;
    return 0;
}



