#!/usr/bin/env bash
# Compiles all C++ files in src/ and gui/, links GTK3, and runs the desktop app.
set -e

# Always work from the project root (the folder that contains this script).
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT_DIR"

# Check for the C++ compiler.
if ! command -v g++ >/dev/null 2>&1; then
    echo "Error: g++ was not found. Install it with: sudo apt install g++"
    exit 1
fi

# Check for GTK3 development files (used only by the gui/ folder).
if ! command -v pkg-config >/dev/null 2>&1 || ! pkg-config --exists gtk+-3.0; then
    echo "Error: GTK3 development files were not found."
    echo "Ubuntu/Debian: sudo apt install libgtk-3-dev"
    echo "Fedora:        sudo dnf install gtk3-devel"
    echo "Arch:          sudo pacman -S gtk3"
    exit 1
fi

# Check for the official ECU logo used in the header.
if [ ! -f "$ROOT_DIR/gui/assets/ecu-logo.png" ]; then
    echo "Error: gui/assets/ecu-logo.png was not found."
    exit 1
fi

# Compiler flags and linker flags for GTK3 (kept separate so the libraries come last).
GTK_CFLAGS=$(pkg-config --cflags gtk+-3.0)
GTK_LIBS=$(pkg-config --libs gtk+-3.0)

# Compile the core classes from src/ and the GUI from gui/ into one program.
# ECU_LOGO_PATH is the absolute path of the logo, so it loads from any working directory.
mkdir -p "$ROOT_DIR/build"
g++ -std=c++11 -O2 -Wall -I"$ROOT_DIR/include" \
    -DECU_LOGO_PATH="\"$ROOT_DIR/gui/assets/ecu-logo.png\"" \
    -DPRESENTATION_PATH="\"$ROOT_DIR/presentation/index.html\"" \
    $GTK_CFLAGS \
    "$ROOT_DIR"/src/*.cpp "$ROOT_DIR"/gui/*.cpp \
    -o "$ROOT_DIR/build/parking" $GTK_LIBS

# Start the desktop application immediately.
echo "Starting Parking Management System..."
"$ROOT_DIR/build/parking"
