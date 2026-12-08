
#include <iostream>
#include <string>
using namespace std;

// Interface (Abstract Class)
class IBookable
{
public:
    virtual double calculateFare(int distance) = 0;
    virtual int checkAvailability() = 0;
    virtual void displayDetails() = 0;

    virtual ~IBookable() {}
};

// Bus Class
class Bus : public IBookable
{
private:
    double farePerKm;
    int seats;

public:
    Bus()
    {
        farePerKm = 20;
        seats = 40;
    }

    double calculateFare(int distance) override
    {
        return distance * farePerKm;
    }

    int checkAvailability() override
    {
        return seats;
    }

    void displayDetails() override
    {
        cout << "\n[Bus Info]" << endl;
        cout << "Fare per km: " << farePerKm << endl;
        cout << "Seats Available: " << seats << endl;
    }
};

// Taxi Class
class Taxi : public IBookable
{
private:
    double farePerKm;
    int availableSlots;

public:
    Taxi()
    {
        farePerKm = 30;
        availableSlots = 3;
    }

    void setAvailability(int slots)
    {
        availableSlots = slots;
    }

    double calculateFare(int distance) override
    {
        return distance * farePerKm;
    }

    int checkAvailability() override
    {
        return availableSlots;
    }

    void displayDetails() override
    {
        cout << "\n[Taxi Info]" << endl;
        cout << "Fare per km: " << farePerKm << endl;
        cout << "Available Booking Slots: "
             << availableSlots << endl;
    }
};

// Train Class
class Train : public IBookable
{
private:
    string classType;
    double farePerKm;
    int seats;

public:
    Train()
    {
        classType = "Economy";
        farePerKm = 10;
        seats = 50;
    }

    void setClassType(string type)
    {
        classType = type;

        if (classType == "AC")
        {
            farePerKm = 15;
        }
        else
        {
            classType = "Economy";
            farePerKm = 10;
        }
    }

    double calculateFare(int distance) override
    {
        return distance * farePerKm;
    }

    int checkAvailability() override
    {
        return seats;
    }

    void displayDetails() override
    {
        cout << "\n[Train Info]" << endl;
        cout << "Class: " << classType << endl;
        cout << "Fare per km: " << farePerKm << endl;
        cout << "Seats Available: " << seats << endl;
    }
};

// Main Function
int main()
{
    // Creating objects
    Bus bus;
    Taxi taxi;
    Train train;

    // Array of IBookable pointers
    IBookable* vehicles[3];

    vehicles[0] = &bus;
    vehicles[1] = &taxi;
    vehicles[2] = &train;

    int choice;
    int distance;
    char confirm;

    cout << "Welcome to the Transport Booking System!"
         << endl;

    cout << "\nChoose a transport mode:" << endl;
    cout << "1. Bus" << endl;
    cout << "2. Taxi" << endl;
    cout << "3. Train" << endl;

    cout << "\nEnter choice: ";
    cin >> choice;

    // Checking valid transport choice
    if (choice < 1 || choice > 3)
    {
        cout << "Invalid choice!" << endl;
        return 0;
    }

    // Selecting train class
    if (choice == 3)
    {
        int classChoice;

        cout << "\nSelect Train Class:" << endl;
        cout << "1. Economy" << endl;
        cout << "2. AC" << endl;

        cout << "Enter class choice: ";
        cin >> classChoice;

        if (classChoice == 1)
        {
            train.setClassType("Economy");
        }
        else if (classChoice == 2)
        {
            train.setClassType("AC");
        }
        else
        {
            cout << "Invalid class choice!" << endl;
            return 0;
        }
    }

    // Taking travel distance
    cout << "\nEnter travel distance (in km): ";
    cin >> distance;

    if (distance <= 0)
    {
        cout << "Invalid distance!" << endl;
        return 0;
    }

    // Selecting transport using base class pointer
    IBookable* selectedVehicle = vehicles[choice - 1];

    // Displaying vehicle details
    selectedVehicle->displayDetails();

    // Calculating fare
    double totalFare =
        selectedVehicle->calculateFare(distance);

    cout << "\nTotal Fare: "
         << totalFare << " PKR" << endl;

    // Checking availability
    int available =
        selectedVehicle->checkAvailability();

    if (available > 0)
    {
        cout << "Availability: Available" << endl;

        cout << "\nConfirm Booking? (Y/N): ";
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y')
        {
            cout << "\nBooking Confirmed!" << endl;
        }
        else
        {
            cout << "\nBooking Cancelled!" << endl;
        }
    }
    else
    {
        cout << "Availability: Not Available" << endl;
        cout << "Sorry! No seats or slots available."
             << endl;
    }

    return 0;
}







