
#include <iostream>
#include <stdexcept>
using namespace std;

int main() {
    try {
        int choice;
        cout << "Enter 1 for Insufficient Balance or 2 for Invalid Amount: ";
        cin >> choice;

        if (choice == 1) {
            throw runtime_error("Insufficient Balance!");
        }

        if (choice == 2) {
            throw invalid_argument("Invalid Amount!");
        }
    }
    catch (const runtime_error& e) {
        cout << "ATM Error: " << e.what() << endl;
    }
    catch (const invalid_argument& e) {
        cout << "Input Error: " << e.what() << endl;
    }

    return 0;
}


