#pragma once
#include "Vehicle.h"

// Motorcycle is a Vehicle (inheritance).
// It gives its own version of calculateFee() and getType().
class Motorcycle : public Vehicle {
public:
    Motorcycle(const std::string& plate, int hour);

    double calculateFee(int hours) override;   // 5 per hour
    std::string getType() override;            // returns "Motorcycle"
};
