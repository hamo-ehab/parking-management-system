#pragma once
#include "Vehicle.h"

// Car is a Vehicle (inheritance).
// It gives its own version of calculateFee() and getType().
class Car : public Vehicle {
public:
    Car(const std::string& plate, int hour);

    double calculateFee(int hours) override;   // 10 per hour
    std::string getType() override;            // returns "Car"
};
