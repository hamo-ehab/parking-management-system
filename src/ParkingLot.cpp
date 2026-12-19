#include "ParkingLot.h"

// Constructor: nullptr means the slot is empty.
ParkingLot::ParkingLot() {
    for (int i = 0; i < MAX_SLOTS; i++) {
        slots[i] = nullptr;
    }
}

// Destructor: delete every vehicle that is still parked.
// "delete nullptr" is safe and does nothing.
ParkingLot::~ParkingLot() {
    for (int i = 0; i < MAX_SLOTS; i++) {
        delete slots[i];
    }
}

// Parks a vehicle in the first empty slot.
// Returns the slot number (1 to 10), or -1 when parking fails.
int ParkingLot::parkVehicle(Vehicle* vehicle) {
    if (vehicle == nullptr) {
        return -1;
    }

    // The same plate number cannot be parked twice.
    if (findSlotByPlate(vehicle->getPlateNumber()) != -1) {
        return -1;
    }

    // Find the first empty slot.
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (slots[i] == nullptr) {
            slots[i] = vehicle;
            return i + 1;   // slots are numbered 1 to 10 for the user
        }
    }

    return -1;   // no empty slot was found, so the lot is full
}

// Parks a vehicle in a chosen slot (1 to 10).
// Returns the slot number, or -1 when parking fails.
int ParkingLot::parkVehicleAt(Vehicle* vehicle, int slot) {
    if (vehicle == nullptr) {
        return -1;
    }
    if (slot < 1 || slot > MAX_SLOTS) {
        return -1;
    }

    // The chosen slot must be empty.
    if (slots[slot - 1] != nullptr) {
        return -1;
    }

    // The same plate number cannot be parked twice.
    if (findSlotByPlate(vehicle->getPlateNumber()) != -1) {
        return -1;
    }

    slots[slot - 1] = vehicle;
    return slot;
}

// Removes the vehicle in a slot and returns its parking fee.
// Special return values: -1 = invalid/empty slot, -2 = exit hour before entry hour.
double ParkingLot::removeVehicle(int slot, int exitHour, int& chargedHours) {
    chargedHours = 0;

    if (slot < 1 || slot > MAX_SLOTS) {
        return -1;
    }

    int index = slot - 1;
    if (slots[index] == nullptr) {
        return -1;
    }

    int entryHour = slots[index]->getEntryHour();
    if (exitHour < entryHour) {
        return -2;
    }

    // The minimum charge is one hour.
    int hours = exitHour - entryHour;
    if (hours < 1) {
        hours = 1;
    }

    // POLYMORPHISM: calculateFee() runs the Car or Motorcycle version,
    // depending on the real object that the Vehicle* pointer points to.
    double fee = slots[index]->calculateFee(hours);

    chargedHours = hours;
    delete slots[index];        // free the vehicle's memory
    slots[index] = nullptr;     // mark the slot as empty again
    return fee;
}

// Counts and returns the empty slots.
int ParkingLot::getAvailableSlots() const {
    int count = 0;
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (slots[i] == nullptr) {
            count++;
        }
    }
    return count;
}

// Returns the total number of slots.
int ParkingLot::getCapacity() const {
    return MAX_SLOTS;
}

// Returns true when the slot number is valid and empty.
bool ParkingLot::isSlotEmpty(int slot) const {
    if (slot < 1 || slot > MAX_SLOTS) {
        return false;
    }
    return slots[slot - 1] == nullptr;
}

// Builds a short readable text about one slot.
std::string ParkingLot::getSlotInfo(int slot) const {
    if (slot < 1 || slot > MAX_SLOTS) {
        return "Invalid slot";
    }

    Vehicle* vehicle = slots[slot - 1];
    if (vehicle == nullptr) {
        return "Empty";
    }

    // POLYMORPHISM: getType() runs the Car or Motorcycle version.
    std::string info = vehicle->getPlateNumber();
    info = info + " (" + vehicle->getType();
    info = info + ", entry hour " + std::to_string(vehicle->getEntryHour()) + ")";
    return info;
}

// Finds the slot number of a plate, or -1 if the plate is not parked.
int ParkingLot::findSlotByPlate(const std::string& plate) const {
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (slots[i] != nullptr) {
            if (slots[i]->getPlateNumber() == plate) {
                return i + 1;
            }
        }
    }
    return -1;
}
