# Parking Management System

A pure C++ parking management project with a native light-theme desktop GUI (GTK3)
in the style of ecu.edu.eg, with the official ECU logo in the header.
All parking logic is in `include/` and `src/`. All GUI code is in `gui/`.
An interactive HTML presentation of the project is in `presentation/index.html`.

## Run

```bash
./launch.sh
```

`launch.sh` compiles every `.cpp` file in `src/` and `gui/`, links GTK3, and starts the app.

### Requirements (Linux)

- `g++` (C++11 or newer)
- GTK3 development files and `pkg-config`

Install on Ubuntu / Debian:

```bash
sudo apt install g++ libgtk-3-dev pkg-config
```

## Features

- Visual grid of 10 parking slots: **green = empty**, **red = occupied** (shows plate, type, entry hour).
- Click a slot card to select it: a red slot fills Remove & Pay, and a green slot is used by the next car you park.
- **Park Vehicle**: plate number, type (Car / Motorcycle), entry hour. It parks in the selected slot, or in the first free slot when nothing is selected.
- **Remove & Pay**: slot number or plate number, exit hour; the fee is calculated automatically.
- **Guide**: an in-window tour that highlights each part of the window and dims the rest, with Next / Skip. It opens automatically at every start and can be replayed from the Guide button.
- **Team**: popup with the team leader and all members with their IDs.
- **Presentation**: the top-bar button (or F5) opens `presentation/index.html` in the default browser. The presentation starts with a short keyboard intro: press Enter to open the deck.

Rates: Car = 10 EGP per hour, Motorcycle = 5 EGP per hour. Minimum charge = 1 hour. Hours are 0 to 23.

## Folder structure

```
parking-management-system/
├── include/    Vehicle.h, Car.h, Motorcycle.h, ParkingLot.h
├── src/        Vehicle.cpp, Car.cpp, Motorcycle.cpp, ParkingLot.cpp
├── gui/        AppState.h, Dialogs.h, Dialogs.cpp, ParkingGui.h, ParkingGui.cpp, main.cpp
├── gui/assets/ecu-logo.png   Official ECU logo (shown in the header)
├── presentation/             Interactive HTML presentation (9 slides) + team avatar images
├── launch.sh   Compiles and runs the app
└── README.md
```

## OOP map

| Concept | Where |
|---|---|
| Abstract class + pure virtual functions | `Vehicle` (`calculateFee`, `getType`) |
| Encapsulation | private `plateNumber`, `entryHour` in `Vehicle`; private `slots` array in `ParkingLot` |
| Inheritance | `Car` and `Motorcycle` inherit from `Vehicle` |
| Polymorphism | `ParkingLot` stores `Vehicle*` pointers and calls `calculateFee()` / `getType()` on them |

## Team

- Muhammad Ehab Mus'ad Al-Hussaini — `692500788` (Team Leader)
- Mostafa Mohamed Hassaan Abdelhafez Hassaan — `692600475`
- Omar Ahmed Kamal Mohamed Ali — `692500552`
- Helmy Abobakr Nagy Mohamed Metwaly — `692500369`
- Mohamed Aboubakr Tawfik Ahmed Youssef — `692500030`
# parking-management-system
