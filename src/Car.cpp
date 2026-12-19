#include "Car.h"

// Constructor: passes the plate and hour to the Vehicle constructor.
Car::Car(const std::string& plate, int hour) : Vehicle(plate, hour) {
}

// A car costs 10 per hour.
double Car::calculateFee(int hours) {
    return hours * 10.0;
}

// Returns the type name used by the GUI and the slot info text.
std::string Car::getType() {
    return "Car";
}
