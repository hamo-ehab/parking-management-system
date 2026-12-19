#pragma once
#include <gtk/gtk.h>
#include "ParkingLot.h"

// Total number of slots in the parking lot (same as ParkingLot::MAX_SLOTS).
const int SLOT_COUNT = 10;

// All widgets and data of the single application window are stored here.
// There is only one window, so one shared state object (app) is enough.
struct AppState {
    ParkingLot lot;   // the parking logic object (from include/ and src/)

    GtkWidget* window;
    GtkWidget* overlay;     // sits above the window content (used by the Guide)

    // Parking slots grid (index 0 = Slot 1, index 9 = Slot 10).
    GtkWidget* slotCards[SLOT_COUNT];       // colored event boxes
    GtkWidget* slotInfoLabels[SLOT_COUNT];  // text inside each box
    int selectedSlot;                       // 1 to 10, or 0 when nothing is selected

    // Main parts of the window (the Guide highlights them one by one).
    GtkWidget* slotsArea;
    GtkWidget* parkPanel;
    GtkWidget* removePanel;
    GtkWidget* statusBar;
    GtkWidget* topButtons;   // the Guide and Team buttons together

    // Park Vehicle panel inputs.
    GtkWidget* plateEntry;
    GtkWidget* typeCombo;
    GtkWidget* entryHourSpin;

    // Remove & Pay panel inputs.
    GtkWidget* removeTargetEntry;
    GtkWidget* exitHourSpin;

    // Bottom status bar.
    GtkWidget* statusLabel;
    GtkWidget* countLabel;

    // Guide tour (drawn on top of the main window).
    GtkWidget* tourDim;        // dark layer with a clear hole around the target
    GtkWidget* tourCard;       // small white card with the step text and buttons
    GtkWidget* guideStepLabel;
    GtkWidget* guideTitleLabel;
    GtkWidget* guideTextLabel;
    GtkWidget* guideNextButton;
    int guideStep;
    bool tourVisible;

    // Team popup.
    GtkWidget* teamWindow;
};

// The one and only application state (created in ParkingGui.cpp).
extern AppState app;
