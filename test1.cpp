#include <iostream>
using namespace std;

class ATM {
private:
    int balance = 10000;

    // Internal implementation
    void processTransaction(int amount) {
        balance = balance - amount;
        cout << "Transaction processed." << endl;
    }

public:
    // Simple interface for users
    void withdraw(int amount) {
        if (amount > 0 && amount <= balance) {
            processTransaction(amount);

            cout << "Withdrawn: Rs. " << amount << endl;
        }
        else {
            cout << "Invalid amount or insufficient balance." << endl;
        }
    }

    void checkBalance() {
        cout << "Balance: Rs. " << balance << endl;
    }
};

int main() {
    ATM atm;

    atm.checkBalance();
    atm.withdraw(15000);
    atm.checkBalance();

    return 0;
}

