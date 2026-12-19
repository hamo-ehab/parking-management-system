#include "Vehicle.h"

// Constructor: stores the plate number and the entry hour.
Vehicle::Vehicle(const std::string& plate, int hour) {
    plateNumber = plate;
    entryHour = hour;
}

// Virtual destructor: lets "delete vehiclePointer" free the correct child object.
Vehicle::~Vehicle() {
}

// Returns the plate number of this vehicle.
std::string Vehicle::getPlateNumber() const {
    return plateNumber;
}

// Returns the hour when this vehicle entered the parking lot.
int Vehicle::getEntryHour() const {
    return entryHour;
}
