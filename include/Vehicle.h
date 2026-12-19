#pragma once
#include <string>

// Vehicle is an ABSTRACT base class: it cannot be created directly.
// It stores the data shared by every vehicle (plate number and entry hour).
// The = 0 functions are PURE VIRTUAL, so every child class must implement them.
class Vehicle {
private:
    // Encapsulation: private data can only be read through the getters below.
    std::string plateNumber;
    int entryHour;

public:
    Vehicle(const std::string& plate, int hour);
    virtual ~Vehicle();

    // Simple getters for the private data.
    std::string getPlateNumber() const;
    int getEntryHour() const;

    // Pure virtual functions (the two classes below must provide their own version).
    virtual double calculateFee(int hours) = 0;   // returns the parking fee
    virtual std::string getType() = 0;            // returns "Car" or "Motorcycle"
};
