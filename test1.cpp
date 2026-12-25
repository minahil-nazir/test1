
#include <iostream>
#include <string>
using namespace std;

// Component Class
class Room {
private:
    string type;

public:
    // Constructor
    Room(string t) {
        type = t;
        cout << type << " created." << endl;
    }

    // Display Function
    void showInfo() const {
        cout << "Room: " << type << endl;
    }

    // Destructor
    ~Room() {
        cout << type << " destroyed." << endl;
    }
};

// Composite Class
class House {
private:
    Room bedroom;
    Room kitchen;

public:
    // Constructor
    House() : bedroom("Bedroom"), kitchen("Kitchen") {
        cout << "House created." << endl;
    }

    // Display Function
    void showRooms() const {
        bedroom.showInfo();
        kitchen.showInfo();
    }

    // Destructor
    ~House() {
        cout << "House destructor executed." << endl;
    }
};

// Main Function
int main() {

    {
        // Create House object
        House h1;

        // Display room information
        h1.showRooms();

    } // House and its Rooms are destroyed here

    cout << "Program continues..." << endl;

    return 0;
}


