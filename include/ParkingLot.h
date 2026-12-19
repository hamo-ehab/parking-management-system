#pragma once
#include <string>
#include "Vehicle.h"

// ParkingLot owns 10 parking slots.
// Each slot holds a Vehicle* pointer (or nullptr when the slot is empty).
// Because the pointers are of type Vehicle*, the lot can hold both
// Car objects and Motorcycle objects and call their functions polymorphically.
class ParkingLot {
private:
    static const int MAX_SLOTS = 10;
    Vehicle* slots[MAX_SLOTS];   // index 0 = Slot 1, index 9 = Slot 10

public:
    ParkingLot();    // makes all slots empty
    ~ParkingLot();   // deletes every vehicle that is still parked

    // Parks a vehicle in the first empty slot.
    // Returns the slot number (1 to 10), or -1 if the lot is full
    // or the same plate number is already parked.
    int parkVehicle(Vehicle* vehicle);

    // Parks a vehicle in a chosen slot (1 to 10).
    // Returns the slot number, or -1 if the slot number is invalid,
    // the slot is occupied, or the same plate number is already parked.
    int parkVehicleAt(Vehicle* vehicle, int slot);

    // Removes the vehicle in a slot (1 to 10) and returns the fee.
    // Returns -1 if the slot number is invalid or the slot is empty.
    // Returns -2 if exitHour is before the vehicle's entry hour.
    // The number of charged hours is saved in chargedHours.
    double removeVehicle(int slot, int exitHour, int& chargedHours);

    // Returns how many slots are empty (0 to 10).
    int getAvailableSlots() const;

    // Returns the total number of slots (10).
    int getCapacity() const;

    // Returns true if the slot (1 to 10) is empty.
    bool isSlotEmpty(int slot) const;

    // Returns a short text about a slot (1 to 10), for example:
    // "Empty"  or  "ABC-123 (Car, entry hour 8)".
    std::string getSlotInfo(int slot) const;

    // Returns the slot number (1 to 10) of a plate, or -1 if it is not parked.
    int findSlotByPlate(const std::string& plate) const;
};
