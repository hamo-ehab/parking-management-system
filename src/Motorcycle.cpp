#include "Motorcycle.h"

// Constructor: passes the plate and hour to the Vehicle constructor.
Motorcycle::Motorcycle(const std::string& plate, int hour) : Vehicle(plate, hour) {
}

// A motorcycle costs 5 per hour.
double Motorcycle::calculateFee(int hours) {
    return hours * 5.0;
}

// Returns the type name used by the GUI and the slot info text.
std::string Motorcycle::getType() {
    return "Motorcycle";
}
