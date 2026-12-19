// Main window of the Parking Management System desktop app (GTK3).
// This file contains only GUI code. The parking rules live in include/ and src/.
#include "ParkingGui.h"
#include "AppState.h"
#include "Dialogs.h"

#include <gtk/gtk.h>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include "Car.h"
#include "Motorcycle.h"

using namespace std;

// The one shared application state (declared as "extern AppState app" in AppState.h).
AppState app;

// Path of the official ECU logo. launch.sh passes the absolute path at compile time,
// so the logo is found from any working directory. The relative path is a fallback.
#ifndef ECU_LOGO_PATH
#define ECU_LOGO_PATH "gui/assets/ecu-logo.png"
#endif

// Path of the HTML presentation. launch.sh passes the absolute path at compile time.
#ifndef PRESENTATION_PATH
#define PRESENTATION_PATH "presentation/index.html"
#endif

// =====================================================================
//  LIGHT THEME (CSS) - inspired by ecu.edu.eg
//  Off-white page, white cards, deep navy primary, ECU crimson accent.
// =====================================================================

const char* APP_CSS =
    "window { background-color: #F5F7FA; color: #0F172A; }\n"
    "#guide-window, #team-window { background-color: #FFFFFF; }\n"
    ".brand-strip { background-image: linear-gradient(to right, #0B2A5B, #1E4E9A, #BE1115); }\n"
    ".top-bar { background-color: #FFFFFF; border-bottom: 1px solid #E2E8F0; }\n"
    ".top-divider { background-color: #E2E8F0; }\n"
    ".logo-fallback { background-color: #0B2A5B; color: #FFFFFF; font-size: 16px; font-weight: bold; padding: 8px 12px; border-radius: 8px; }\n"
    ".app-title { color: #0B2A5B; font-size: 20px; font-weight: bold; }\n"
    ".app-subtitle { color: #64748B; font-size: 12px; }\n"
    ".section-title { color: #0B2A5B; font-size: 17px; font-weight: bold; }\n"
    ".accent-navy { background-color: #0B2A5B; border-radius: 2px; }\n"
    ".accent-crimson { background-color: #BE1115; border-radius: 2px; }\n"
    ".field-label { color: #334155; font-size: 12px; font-weight: bold; }\n"
    ".hint { color: #64748B; font-size: 12px; }\n"
    ".legend-text { color: #475569; font-size: 12px; font-weight: bold; }\n"
    "button.top-button { background-image: none; background-color: #FFFFFF; color: #0B2A5B; border: 1px solid #CBD5E1; border-radius: 8px; padding: 7px 16px; font-weight: bold; box-shadow: none; text-shadow: none; }\n"
    "button.top-button:hover { background-color: #EFF4FB; border-color: #94A3B8; }\n"
    "button.top-button:active { background-color: #E2EAF6; }\n"
    "button.top-primary-button { background-image: none; background-color: #0B2A5B; color: #FFFFFF; border: 1px solid #0B2A5B; border-radius: 8px; padding: 7px 16px; font-weight: bold; box-shadow: none; text-shadow: none; }\n"
    "button.top-primary-button:hover { background-color: #123E7C; border-color: #123E7C; }\n"
    "button.top-primary-button:active { background-color: #081F42; }\n"
    "button.primary-button { background-image: none; background-color: #0B2A5B; color: #FFFFFF; border: 1px solid #0B2A5B; border-radius: 8px; padding: 10px 14px; font-weight: bold; box-shadow: none; text-shadow: none; }\n"
    "button.primary-button:hover { background-color: #123E7C; border-color: #123E7C; }\n"
    "button.primary-button:active { background-color: #081F42; }\n"
    "button.danger-button { background-image: none; background-color: #BE1115; color: #FFFFFF; border: 1px solid #BE1115; border-radius: 8px; padding: 10px 14px; font-weight: bold; box-shadow: none; text-shadow: none; }\n"
    "button.danger-button:hover { background-color: #D2232A; border-color: #D2232A; }\n"
    "button.danger-button:active { background-color: #9B0D11; }\n"
    "button.ghost-button { background-image: none; background-color: #FFFFFF; color: #0B2A5B; border: 1px solid #CBD5E1; border-radius: 8px; padding: 9px 16px; font-weight: bold; box-shadow: none; text-shadow: none; }\n"
    "button.ghost-button:hover { background-color: #F1F5F9; border-color: #94A3B8; }\n"
    "entry.input { background-image: none; background-color: #FFFFFF; color: #0F172A; border: 1px solid #CBD5E1; border-radius: 8px; padding: 8px 10px; box-shadow: none; }\n"
    "entry.input:focus { border-color: #0B2A5B; }\n"
    ".panel { background-color: #FFFFFF; border: 1px solid #E2E8F0; border-radius: 12px; box-shadow: 0 2px 6px rgba(15, 23, 42, 0.07); }\n"
    ".status-bar { background-color: #FFFFFF; border-top: 1px solid #E2E8F0; }\n"
    ".status-info { color: #475569; font-size: 13px; }\n"
    ".status-ok { color: #15803D; font-size: 13px; font-weight: bold; }\n"
    ".status-error { color: #B91C1C; font-size: 13px; font-weight: bold; }\n"
    ".count-text { color: #0B2A5B; font-size: 13px; font-weight: bold; }\n"
    ".slot-card { border-radius: 12px; }\n"
    ".slot-card:hover { box-shadow: 0 0 0 2px #94A3B8; }\n"
    ".slot-card.slot-selected { box-shadow: 0 0 0 3px #0B2A5B, 0 4px 14px rgba(11, 42, 91, 0.28); }\n"
    ".slot-empty { background-color: #ECFDF3; border: 2px solid #16A34A; }\n"
    ".slot-occupied { background-color: #FEF2F2; border: 2px solid #DC2626; }\n"
    ".slot-title { font-size: 12px; font-weight: bold; }\n"
    ".slot-info { font-size: 13px; font-weight: bold; }\n"
    ".slot-empty .slot-title { color: #166534; }\n"
    ".slot-empty .slot-info { color: #14532D; }\n"
    ".slot-occupied .slot-title { color: #991B1B; }\n"
    ".slot-occupied .slot-info { color: #7F1D1D; }\n"
    ".dot-empty { background-color: #16A34A; border-radius: 6px; }\n"
    ".dot-occupied { background-color: #DC2626; border-radius: 6px; }\n"
    ".guide-step { color: #BE1115; font-size: 12px; font-weight: bold; }\n"
    ".guide-title { color: #0B2A5B; font-size: 19px; font-weight: bold; }\n"
    ".guide-text { color: #334155; font-size: 14px; }\n"
    ".team-heading { color: #0B2A5B; font-size: 19px; font-weight: bold; }\n"
    ".team-role { color: #BE1115; font-size: 11px; font-weight: bold; }\n"
    ".leader-card { background-color: #EFF4FB; border: 1px solid #0B2A5B; border-radius: 10px; }\n"
    ".member-row { background-color: #F8FAFC; border: 1px solid #E2E8F0; border-radius: 10px; }\n"
    ".member-name { color: #0F172A; font-size: 13px; font-weight: bold; }\n"
    ".member-id { color: #0B2A5B; font-size: 13px; font-weight: bold; }\n"
    ".tour-card { background-color: #FFFFFF; border: 1px solid #E2E8F0; border-radius: 14px; box-shadow: 0 8px 24px rgba(15, 23, 42, 0.30); }\n";

// =====================================================================
//  SMALL GUI HELPERS
// =====================================================================

// Adds one CSS class to a widget.
void addClass(GtkWidget* widget, const char* name) {
    gtk_style_context_add_class(gtk_widget_get_style_context(widget), name);
}

// Creates a label with a CSS class.
GtkWidget* makeLabel(const char* text, const char* styleClass) {
    GtkWidget* label = gtk_label_new(text);
    addClass(label, styleClass);
    return label;
}

// Creates a button with a CSS class and an optional click callback.
GtkWidget* makeButton(const char* text, const char* styleClass, GCallback onClick) {
    GtkWidget* button = gtk_button_new_with_label(text);
    addClass(button, styleClass);
    if (onClick != nullptr) {
        g_signal_connect(button, "clicked", onClick, nullptr);
    }
    return button;
}

// Creates the small bold label that sits above an input field.
GtkWidget* makeFieldLabel(const char* text) {
    GtkWidget* label = makeLabel(text, "field-label");
    gtk_label_set_xalign(GTK_LABEL(label), 0.0f);
    gtk_widget_set_margin_top(label, 4);
    return label;
}

// =====================================================================
//  TEXT HELPERS
// =====================================================================

// Removes spaces from the start and the end of a text.
string trimText(const string& text) {
    int start = 0;
    int end = (int)text.size();

    while (start < end && isspace((unsigned char)text[start])) {
        start++;
    }
    while (end > start && isspace((unsigned char)text[end - 1])) {
        end--;
    }

    return text.substr(start, end - start);
}

// Returns a copy of the text with all letters in uppercase.
string upperText(const string& text) {
    string result = text;
    for (int i = 0; i < (int)result.size(); i++) {
        result[i] = (char)toupper((unsigned char)result[i]);
    }
    return result;
}

// A plate must be 2 to 12 characters: letters, digits or '-',
// and it must contain at least one letter.
bool isValidPlate(const string& plate) {
    if (plate.size() < 2 || plate.size() > 12) {
        return false;
    }

    bool hasLetter = false;
    for (int i = 0; i < (int)plate.size(); i++) {
        char c = plate[i];
        if (isalpha((unsigned char)c)) {
            hasLetter = true;
        } else if (!isdigit((unsigned char)c) && c != '-') {
            return false;
        }
    }
    return hasLetter;
}

// Returns true if the text is made of digits only (for example "3" or "10").
bool isNumber(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i++) {
        if (!isdigit((unsigned char)text[i])) {
            return false;
        }
    }
    return true;
}

// =====================================================================
//  STATUS BAR AND SLOT GRID UPDATES
// =====================================================================

// Shows a message in the bottom status bar.
// styleClass is "status-ok", "status-error" or "status-info".
void setStatus(const string& text, const string& styleClass) {
    gtk_label_set_text(GTK_LABEL(app.statusLabel), text.c_str());

    GtkStyleContext* context = gtk_widget_get_style_context(app.statusLabel);
    gtk_style_context_remove_class(context, "status-ok");
    gtk_style_context_remove_class(context, "status-error");
    gtk_style_context_remove_class(context, "status-info");
    gtk_style_context_add_class(context, styleClass.c_str());
}

// Draws the dark ring on the selected slot card and removes it from all others.
void updateSelection() {
    for (int i = 0; i < SLOT_COUNT; i++) {
        GtkStyleContext* context = gtk_widget_get_style_context(app.slotCards[i]);
        gtk_style_context_remove_class(context, "slot-selected");
    }

    if (app.selectedSlot >= 1 && app.selectedSlot <= SLOT_COUNT) {
        addClass(app.slotCards[app.selectedSlot - 1], "slot-selected");
    }
}

// Updates the color and text of all 10 slot cards and the counter label.
void refreshSlots() {
    for (int i = 0; i < SLOT_COUNT; i++) {
        int slotNumber = i + 1;
        string info = app.lot.getSlotInfo(slotNumber);
        gtk_label_set_text(GTK_LABEL(app.slotInfoLabels[i]), info.c_str());

        GtkStyleContext* context = gtk_widget_get_style_context(app.slotCards[i]);
        gtk_style_context_remove_class(context, "slot-empty");
        gtk_style_context_remove_class(context, "slot-occupied");

        if (app.lot.isSlotEmpty(slotNumber)) {
            gtk_style_context_add_class(context, "slot-empty");
        } else {
            gtk_style_context_add_class(context, "slot-occupied");
        }
        gtk_widget_queue_draw(app.slotCards[i]);
    }

    string countText = "Available slots: " + to_string(app.lot.getAvailableSlots());
    countText = countText + " / " + to_string(app.lot.getCapacity());
    gtk_label_set_text(GTK_LABEL(app.countLabel), countText.c_str());
}

// =====================================================================
//  SLOT SELECTION (CLICK A SLOT CARD)
// =====================================================================

// Called when the user clicks a slot card.
// An occupied slot fills the Remove & Pay target with its number.
// An empty slot moves the cursor to the plate field.
gboolean onSlotClicked(GtkWidget* card, GdkEventButton* event, gpointer data) {
    (void)data;
    if (event->type != GDK_BUTTON_PRESS || event->button != 1) {
        return FALSE;
    }

    // Find the slot number by comparing the clicked card with our 10 cards.
    int slotNumber = 0;
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (app.slotCards[i] == card) {
            slotNumber = i + 1;
        }
    }
    if (slotNumber == 0) {
        return FALSE;
    }

    app.selectedSlot = slotNumber;
    updateSelection();

    if (app.lot.isSlotEmpty(slotNumber)) {
        setStatus("Slot " + to_string(slotNumber) + " selected. Type a plate number to park in this slot.", "status-info");
        gtk_widget_grab_focus(app.plateEntry);
    } else {
        gtk_entry_set_text(GTK_ENTRY(app.removeTargetEntry), to_string(slotNumber).c_str());
        setStatus("Slot " + to_string(slotNumber) + " selected: " + app.lot.getSlotInfo(slotNumber) + ". Set the exit hour and click Remove & Pay.", "status-info");
        gtk_widget_grab_focus(app.exitHourSpin);
    }

    return TRUE;
}

// =====================================================================
//  ACTIONS: PARK VEHICLE / REMOVE & PAY
// =====================================================================

// Reads the Park Vehicle inputs, creates a Car or Motorcycle object
// and gives it to the ParkingLot.
void parkVehicleFromInputs() {
    string plate = gtk_entry_get_text(GTK_ENTRY(app.plateEntry));
    plate = upperText(trimText(plate));

    if (!isValidPlate(plate)) {
        setStatus("Invalid plate. Use 2-12 letters, digits or '-', and include at least one letter (e.g. ABC-123).", "status-error");
        return;
    }

    // Apply any hour that was typed by hand before reading the spin button.
    gtk_spin_button_update(GTK_SPIN_BUTTON(app.entryHourSpin));
    int entryHour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app.entryHourSpin));
    int typeIndex = gtk_combo_box_get_active(GTK_COMBO_BOX(app.typeCombo));

    // Create the right child object and keep it in a Vehicle* pointer.
    Vehicle* vehicle = nullptr;
    if (typeIndex == 1) {
        vehicle = new Motorcycle(plate, entryHour);
    } else {
        vehicle = new Car(plate, entryHour);
    }

    // The same plate number cannot be parked twice.
    int oldSlot = app.lot.findSlotByPlate(plate);
    if (oldSlot != -1) {
        delete vehicle;
        setStatus("Plate " + plate + " is already parked in Slot " + to_string(oldSlot) + ".", "status-error");
        return;
    }

    // If the user selected a slot, park there. Otherwise take the first free slot.
    int slotNumber = -1;
    if (app.selectedSlot >= 1 && app.selectedSlot <= SLOT_COUNT) {
        if (!app.lot.isSlotEmpty(app.selectedSlot)) {
            delete vehicle;
            setStatus("Slot " + to_string(app.selectedSlot) + " is occupied. Choose an empty slot or remove its vehicle first.", "status-error");
            return;
        }
        slotNumber = app.lot.parkVehicleAt(vehicle, app.selectedSlot);
    } else {
        slotNumber = app.lot.parkVehicle(vehicle);
    }

    // The lot returns the slot number (1 to 10), or -1 when parking fails.
    if (slotNumber == -1) {
        delete vehicle;   // the lot did not take the vehicle, so we free it here
        setStatus("The parking lot is full. Remove a vehicle first.", "status-error");
        return;
    }

    // POLYMORPHISM: getType() calls the Car or Motorcycle version.
    string message = vehicle->getType() + " " + plate + " parked in Slot " + to_string(slotNumber);
    message = message + " (entry hour " + to_string(entryHour) + ").";
    setStatus(message, "status-ok");

    gtk_entry_set_text(GTK_ENTRY(app.plateEntry), "");
    app.selectedSlot = 0;
    updateSelection();
    refreshSlots();
}

// Reads the Remove & Pay inputs, finds the slot, removes the vehicle
// and shows the fee in the status bar.
void removeVehicleFromInputs() {
    string target = gtk_entry_get_text(GTK_ENTRY(app.removeTargetEntry));
    target = trimText(target);

    if (target.empty()) {
        setStatus("Please type a slot number (1-10) or a plate number.", "status-error");
        return;
    }

    // Apply any hour that was typed by hand before reading the spin button.
    gtk_spin_button_update(GTK_SPIN_BUTTON(app.exitHourSpin));
    int exitHour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app.exitHourSpin));
    int slotNumber = -1;

    if (isNumber(target)) {
        // The user typed a slot number.
        if (target.size() > 2) {
            setStatus("Slot number must be from 1 to 10.", "status-error");
            return;
        }
        slotNumber = atoi(target.c_str());
        if (slotNumber < 1 || slotNumber > app.lot.getCapacity()) {
            setStatus("Slot number must be from 1 to 10.", "status-error");
            return;
        }
    } else {
        // The user typed a plate number, so look for the slot of that plate.
        string plate = upperText(target);
        slotNumber = app.lot.findSlotByPlate(plate);
        if (slotNumber == -1) {
            setStatus("No vehicle with plate " + plate + " is parked here.", "status-error");
            return;
        }
    }

    if (app.lot.isSlotEmpty(slotNumber)) {
        setStatus("Slot " + to_string(slotNumber) + " is already empty.", "status-error");
        return;
    }

    // Remember the slot description before the vehicle is removed.
    string info = app.lot.getSlotInfo(slotNumber);

    int hours = 0;
    double fee = app.lot.removeVehicle(slotNumber, exitHour, hours);

    if (fee == -2) {
        setStatus("Exit hour cannot be before the entry hour. The vehicle was not removed.", "status-error");
        return;
    }
    if (fee < 0) {
        setStatus("Could not remove a vehicle from Slot " + to_string(slotNumber) + ".", "status-error");
        return;
    }

    // Format the fee with two digits after the decimal point.
    ostringstream out;
    out << fixed << setprecision(2) << fee;
    string feeText = out.str();

    string message = "Removed " + info + " from Slot " + to_string(slotNumber) + ". ";
    message = message + "Charged " + to_string(hours) + " hour(s). Fee: " + feeText + " EGP.";
    setStatus(message, "status-ok");

    gtk_entry_set_text(GTK_ENTRY(app.removeTargetEntry), "");
    app.selectedSlot = 0;
    updateSelection();
    refreshSlots();
}

// Called when the "Park Vehicle" button is clicked or Enter is pressed in a field.
void onParkClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    parkVehicleFromInputs();
}

// Called when the "Remove & Pay" button is clicked or Enter is pressed in a field.
void onRemoveClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    removeVehicleFromInputs();
}

// =====================================================================
//  OPEN THE PRESENTATION IN THE BROWSER
// =====================================================================

// Opens presentation/index.html in the default web browser.
void openPresentation() {
    string command = "xdg-open \"";
    command = command + PRESENTATION_PATH + "\" >/dev/null 2>&1 &";

    if (system(command.c_str()) == 0) {
        setStatus("Opening the presentation in your browser...", "status-info");
    } else {
        setStatus("Could not open the presentation. Open presentation/index.html in a browser.", "status-error");
    }
}

// Called when the "Presentation" button in the top bar is clicked.
void onPresentationButtonClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    openPresentation();
}

// Pressing F5 in the main window opens the presentation.
gboolean onWindowKeyPress(GtkWidget* widget, GdkEventKey* event, gpointer data) {
    (void)widget;
    (void)data;
    if (event->keyval == GDK_KEY_F5) {
        openPresentation();
        return TRUE;
    }
    return FALSE;
}

// =====================================================================
//  MAIN WINDOW: TOP BAR (ECU LOGO, TITLE, GUIDE AND TEAM BUTTONS)
// =====================================================================

// Loads the official ECU logo and scales it to 40 px high (keeping proportions).
// If the image cannot be loaded, a small text badge is shown instead.
GtkWidget* buildLogoImage() {
    GdkPixbuf* pixbuf = gdk_pixbuf_new_from_file(ECU_LOGO_PATH, nullptr);

    // Second try with the project-relative path (for manual builds).
    if (pixbuf == nullptr) {
        pixbuf = gdk_pixbuf_new_from_file("gui/assets/ecu-logo.png", nullptr);
    }

    if (pixbuf == nullptr) {
        GtkWidget* badge = makeLabel("ECU", "logo-fallback");
        gtk_widget_set_valign(badge, GTK_ALIGN_CENTER);
        return badge;
    }

    int width = gdk_pixbuf_get_width(pixbuf);
    int height = gdk_pixbuf_get_height(pixbuf);
    int logoHeight = 40;
    int logoWidth = 96;
    if (height > 0) {
        logoWidth = (width * logoHeight + height / 2) / height;
    }

    GdkPixbuf* scaled = gdk_pixbuf_scale_simple(pixbuf, logoWidth, logoHeight, GDK_INTERP_BILINEAR);
    GtkWidget* logo = gtk_image_new_from_pixbuf(scaled);
    g_object_unref(scaled);
    g_object_unref(pixbuf);

    gtk_widget_set_valign(logo, GTK_ALIGN_CENTER);
    return logo;
}

// Builds a section heading with a small colored accent bar on its left.
GtkWidget* buildHeading(const char* text, const char* accentClass) {
    GtkWidget* row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);

    GtkWidget* accent = gtk_event_box_new();
    gtk_widget_set_size_request(accent, 4, 18);
    gtk_widget_set_valign(accent, GTK_ALIGN_CENTER);
    addClass(accent, accentClass);
    gtk_box_pack_start(GTK_BOX(row), accent, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(row), makeLabel(text, "section-title"), FALSE, FALSE, 0);
    return row;
}

// Builds the top bar with the ECU logo, the app title, Guide and Team buttons.
GtkWidget* buildTopBar() {
    GtkWidget* bar = gtk_event_box_new();
    addClass(bar, "top-bar");

    GtkWidget* row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_margin_start(row, 22);
    gtk_widget_set_margin_end(row, 22);
    gtk_widget_set_margin_top(row, 12);
    gtk_widget_set_margin_bottom(row, 12);
    gtk_container_add(GTK_CONTAINER(bar), row);

    // Official ECU logo on the left side of the header.
    gtk_box_pack_start(GTK_BOX(row), buildLogoImage(), FALSE, FALSE, 0);

    // Thin vertical divider between the logo and the title.
    GtkWidget* divider = gtk_event_box_new();
    gtk_widget_set_size_request(divider, 1, 34);
    gtk_widget_set_valign(divider, GTK_ALIGN_CENTER);
    addClass(divider, "top-divider");
    gtk_box_pack_start(GTK_BOX(row), divider, FALSE, FALSE, 2);

    // Title and subtitle stacked in a small vertical box.
    GtkWidget* titleBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 1);
    gtk_widget_set_valign(titleBox, GTK_ALIGN_CENTER);

    GtkWidget* title = makeLabel("Parking Management System", "app-title");
    gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
    gtk_box_pack_start(GTK_BOX(titleBox), title, FALSE, FALSE, 0);

    GtkWidget* subtitle = makeLabel("C++ OOP Project  |  Egyptian Chinese University", "app-subtitle");
    gtk_label_set_xalign(GTK_LABEL(subtitle), 0.0f);
    gtk_box_pack_start(GTK_BOX(titleBox), subtitle, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(row), titleBox, FALSE, FALSE, 4);

    // Presentation, Guide and Team buttons grouped together so the tour can highlight them.
    GtkWidget* buttonsBox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget* presentationButton = makeButton("Presentation", "top-button", G_CALLBACK(onPresentationButtonClicked));
    GtkWidget* guideButton = makeButton("Guide", "top-primary-button", G_CALLBACK(onGuideButtonClicked));
    GtkWidget* teamButton = makeButton("Team", "top-button", G_CALLBACK(onTeamButtonClicked));
    gtk_box_pack_start(GTK_BOX(buttonsBox), presentationButton, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(buttonsBox), guideButton, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(buttonsBox), teamButton, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(row), buttonsBox, FALSE, FALSE, 0);
    app.topButtons = buttonsBox;

    return bar;
}

// =====================================================================
//  MAIN WINDOW: LEFT SIDE (10 PARKING SLOTS)
// =====================================================================

// Builds the left side: heading, color legend, 5 x 2 grid of slot cards and a rates note.
GtkWidget* buildSlotsArea() {
    GtkWidget* area = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_hexpand(area, TRUE);
    gtk_widget_set_vexpand(area, TRUE);

    // Heading row: "Parking Slots" on the left, legend on the right.
    GtkWidget* headingRow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);

    GtkWidget* headingAccent = gtk_event_box_new();
    gtk_widget_set_size_request(headingAccent, 4, 18);
    gtk_widget_set_valign(headingAccent, GTK_ALIGN_CENTER);
    addClass(headingAccent, "accent-navy");
    gtk_box_pack_start(GTK_BOX(headingRow), headingAccent, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(headingRow), makeLabel("Parking Slots", "section-title"), FALSE, FALSE, 0);

    GtkWidget* occupiedDot = gtk_event_box_new();
    gtk_widget_set_size_request(occupiedDot, 12, 12);
    gtk_widget_set_valign(occupiedDot, GTK_ALIGN_CENTER);
    addClass(occupiedDot, "dot-occupied");
    gtk_box_pack_end(GTK_BOX(headingRow), occupiedDot, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(headingRow), makeLabel("Occupied", "legend-text"), FALSE, FALSE, 4);

    GtkWidget* emptyDot = gtk_event_box_new();
    gtk_widget_set_size_request(emptyDot, 12, 12);
    gtk_widget_set_valign(emptyDot, GTK_ALIGN_CENTER);
    addClass(emptyDot, "dot-empty");
    gtk_box_pack_end(GTK_BOX(headingRow), emptyDot, FALSE, FALSE, 16);
    gtk_box_pack_end(GTK_BOX(headingRow), makeLabel("Empty", "legend-text"), FALSE, FALSE, 4);

    gtk_box_pack_start(GTK_BOX(area), headingRow, FALSE, FALSE, 0);

    // Grid of 10 slot cards: 5 columns, 2 rows.
    GtkWidget* grid = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grid), 12);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 12);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_row_homogeneous(GTK_GRID(grid), TRUE);
    gtk_widget_set_hexpand(grid, TRUE);
    gtk_widget_set_vexpand(grid, TRUE);
    gtk_box_pack_start(GTK_BOX(area), grid, TRUE, TRUE, 0);

    for (int i = 0; i < SLOT_COUNT; i++) {
        int slotNumber = i + 1;

        // The card itself is an event box so that CSS can color it.
        GtkWidget* card = gtk_event_box_new();
        addClass(card, "slot-card");
        gtk_widget_set_hexpand(card, TRUE);
        gtk_widget_set_vexpand(card, TRUE);
        gtk_widget_set_size_request(card, -1, 90);

        // Slot cards can be clicked to select a slot.
        gtk_widget_add_events(card, GDK_BUTTON_PRESS_MASK);
        g_signal_connect(card, "button-press-event", G_CALLBACK(onSlotClicked), nullptr);

        // Text inside the card is centered vertically and horizontally.
        GtkWidget* cardBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_set_halign(cardBox, GTK_ALIGN_CENTER);
        gtk_widget_set_valign(cardBox, GTK_ALIGN_CENTER);
        gtk_widget_set_margin_start(cardBox, 8);
        gtk_widget_set_margin_end(cardBox, 8);
        gtk_widget_set_margin_top(cardBox, 8);
        gtk_widget_set_margin_bottom(cardBox, 8);
        gtk_container_add(GTK_CONTAINER(card), cardBox);

        string slotText = "Slot " + to_string(slotNumber);
        gtk_box_pack_start(GTK_BOX(cardBox), makeLabel(slotText.c_str(), "slot-title"), FALSE, FALSE, 0);

        GtkWidget* infoLabel = makeLabel("Empty", "slot-info");
        gtk_label_set_line_wrap(GTK_LABEL(infoLabel), TRUE);
        gtk_label_set_justify(GTK_LABEL(infoLabel), GTK_JUSTIFY_CENTER);
        gtk_label_set_max_width_chars(GTK_LABEL(infoLabel), 15);
        gtk_box_pack_start(GTK_BOX(cardBox), infoLabel, FALSE, FALSE, 0);

        app.slotCards[i] = card;
        app.slotInfoLabels[i] = infoLabel;

        int column = i % 5;
        int row = i / 5;
        gtk_grid_attach(GTK_GRID(grid), card, column, row, 1, 1);
    }

    // Small rates note under the grid.
    GtkWidget* ratesBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    addClass(ratesBox, "panel");
    gtk_widget_set_hexpand(ratesBox, TRUE);
    gtk_box_pack_start(GTK_BOX(area), ratesBox, FALSE, FALSE, 0);

    GtkWidget* ratesLabel = makeLabel("Car = 10 EGP per hour, Motorcycle = 5 EGP per hour. Minimum charge = 1 hour. Green = Empty, Red = Occupied.", "hint");
    gtk_label_set_line_wrap(GTK_LABEL(ratesLabel), TRUE);
    gtk_label_set_xalign(GTK_LABEL(ratesLabel), 0.0f);
    gtk_label_set_max_width_chars(GTK_LABEL(ratesLabel), 92);
    gtk_widget_set_margin_start(ratesLabel, 14);
    gtk_widget_set_margin_end(ratesLabel, 14);
    gtk_widget_set_margin_top(ratesLabel, 9);
    gtk_widget_set_margin_bottom(ratesLabel, 9);
    gtk_container_add(GTK_CONTAINER(ratesBox), ratesLabel);

    return area;
}

// =====================================================================
//  MAIN WINDOW: RIGHT SIDE (PARK PANEL AND REMOVE PANEL)
// =====================================================================

// Wraps a content box inside a white rounded panel with a subtle border and shadow.
GtkWidget* wrapInPanel(GtkWidget* content) {
    GtkWidget* panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    addClass(panel, "panel");
    gtk_container_add(GTK_CONTAINER(panel), content);
    return panel;
}

// Builds the "Park Vehicle" panel and saves its input widgets in app.
GtkWidget* buildParkPanel() {
    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_set_margin_start(box, 16);
    gtk_widget_set_margin_end(box, 16);
    gtk_widget_set_margin_top(box, 14);
    gtk_widget_set_margin_bottom(box, 14);

    gtk_box_pack_start(GTK_BOX(box), buildHeading("Park Vehicle", "accent-navy"), FALSE, FALSE, 0);

    // Plate number input.
    gtk_box_pack_start(GTK_BOX(box), makeFieldLabel("Plate Number"), FALSE, FALSE, 0);
    app.plateEntry = gtk_entry_new();
    addClass(app.plateEntry, "input");
    gtk_entry_set_placeholder_text(GTK_ENTRY(app.plateEntry), "e.g. ABC-123");
    gtk_entry_set_max_length(GTK_ENTRY(app.plateEntry), 12);
    gtk_widget_set_hexpand(app.plateEntry, TRUE);
    g_signal_connect(app.plateEntry, "activate", G_CALLBACK(onParkClicked), nullptr);
    gtk_box_pack_start(GTK_BOX(box), app.plateEntry, FALSE, FALSE, 0);

    // Vehicle type input: index 0 = Car, index 1 = Motorcycle.
    gtk_box_pack_start(GTK_BOX(box), makeFieldLabel("Vehicle Type"), FALSE, FALSE, 0);
    app.typeCombo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app.typeCombo), "Car");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app.typeCombo), "Motorcycle");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app.typeCombo), 0);
    gtk_box_pack_start(GTK_BOX(box), app.typeCombo, FALSE, FALSE, 0);

    // Entry hour input (0 to 23).
    gtk_box_pack_start(GTK_BOX(box), makeFieldLabel("Entry Hour (0 - 23)"), FALSE, FALSE, 0);
    app.entryHourSpin = gtk_spin_button_new_with_range(0, 23, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(app.entryHourSpin), 8);
    gtk_spin_button_set_numeric(GTK_SPIN_BUTTON(app.entryHourSpin), TRUE);
    gtk_entry_set_max_length(GTK_ENTRY(app.entryHourSpin), 2);
    g_signal_connect(app.entryHourSpin, "activate", G_CALLBACK(onParkClicked), nullptr);
    gtk_box_pack_start(GTK_BOX(box), app.entryHourSpin, FALSE, FALSE, 0);

    // Park button.
    GtkWidget* parkButton = makeButton("Park Vehicle", "primary-button", G_CALLBACK(onParkClicked));
    gtk_widget_set_margin_top(parkButton, 8);
    gtk_box_pack_start(GTK_BOX(box), parkButton, FALSE, FALSE, 0);

    return wrapInPanel(box);
}

// Builds the "Remove & Pay" panel and saves its input widgets in app.
GtkWidget* buildRemovePanel() {
    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_set_margin_start(box, 16);
    gtk_widget_set_margin_end(box, 16);
    gtk_widget_set_margin_top(box, 14);
    gtk_widget_set_margin_bottom(box, 14);

    gtk_box_pack_start(GTK_BOX(box), buildHeading("Remove & Pay", "accent-crimson"), FALSE, FALSE, 0);

    // Slot number or plate number input.
    gtk_box_pack_start(GTK_BOX(box), makeFieldLabel("Slot Number (1 - 10) or Plate Number"), FALSE, FALSE, 0);
    app.removeTargetEntry = gtk_entry_new();
    addClass(app.removeTargetEntry, "input");
    gtk_entry_set_placeholder_text(GTK_ENTRY(app.removeTargetEntry), "e.g. 3 or ABC-123");
    gtk_entry_set_max_length(GTK_ENTRY(app.removeTargetEntry), 12);
    gtk_widget_set_hexpand(app.removeTargetEntry, TRUE);
    g_signal_connect(app.removeTargetEntry, "activate", G_CALLBACK(onRemoveClicked), nullptr);
    gtk_box_pack_start(GTK_BOX(box), app.removeTargetEntry, FALSE, FALSE, 0);

    // Exit hour input (0 to 23).
    gtk_box_pack_start(GTK_BOX(box), makeFieldLabel("Exit Hour (0 - 23)"), FALSE, FALSE, 0);
    app.exitHourSpin = gtk_spin_button_new_with_range(0, 23, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(app.exitHourSpin), 10);
    gtk_spin_button_set_numeric(GTK_SPIN_BUTTON(app.exitHourSpin), TRUE);
    gtk_entry_set_max_length(GTK_ENTRY(app.exitHourSpin), 2);
    g_signal_connect(app.exitHourSpin, "activate", G_CALLBACK(onRemoveClicked), nullptr);
    gtk_box_pack_start(GTK_BOX(box), app.exitHourSpin, FALSE, FALSE, 0);

    // Remove button.
    GtkWidget* removeButton = makeButton("Remove & Pay", "danger-button", G_CALLBACK(onRemoveClicked));
    gtk_widget_set_margin_top(removeButton, 8);
    gtk_box_pack_start(GTK_BOX(box), removeButton, FALSE, FALSE, 0);

    return wrapInPanel(box);
}

// =====================================================================
//  MAIN WINDOW: BOTTOM STATUS BAR
// =====================================================================

// Builds the bottom bar with the last action message and the free slots counter.
GtkWidget* buildStatusBar() {
    GtkWidget* bar = gtk_event_box_new();
    addClass(bar, "status-bar");

    GtkWidget* row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_widget_set_margin_start(row, 22);
    gtk_widget_set_margin_end(row, 22);
    gtk_widget_set_margin_top(row, 9);
    gtk_widget_set_margin_bottom(row, 9);
    gtk_container_add(GTK_CONTAINER(bar), row);

    app.statusLabel = makeLabel("Ready. Park a vehicle or click Guide to see how the app works.", "status-info");
    gtk_label_set_xalign(GTK_LABEL(app.statusLabel), 0.0f);
    gtk_label_set_line_wrap(GTK_LABEL(app.statusLabel), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(app.statusLabel), 80);
    gtk_box_pack_start(GTK_BOX(row), app.statusLabel, TRUE, TRUE, 0);

    app.countLabel = makeLabel("Available slots: 10 / 10", "count-text");
    gtk_box_pack_end(GTK_BOX(row), app.countLabel, FALSE, FALSE, 0);

    return bar;
}

// =====================================================================
//  APPLICATION START
// =====================================================================

// Loads the CSS above for the whole application.
void loadCss() {
    GtkCssProvider* provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, APP_CSS, -1, nullptr);

    GdkScreen* screen = gdk_screen_get_default();
    gtk_style_context_add_provider_for_screen(
        screen,
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    g_object_unref(provider);
}

// Called when the main window is closed: stops the GTK main loop.
void onWindowDestroy(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    gtk_main_quit();
}

// Starts GTK, builds the main window and shows the Guide automatically.
int runParkingApp(int argc, char* argv[]) {
    if (!gtk_init_check(&argc, &argv)) {
        cerr << "Could not start the GUI. Make sure a desktop display (X11 or Wayland) is available." << endl;
        return 1;
    }

    // Use the light version of the system theme for standard widgets.
    GtkSettings* settings = gtk_settings_get_default();
    g_object_set(settings, "gtk-application-prefer-dark-theme", FALSE, NULL);

    loadCss();

    // Create the main window.
    app.window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(app.window), "Parking Management System");
    gtk_window_set_default_size(GTK_WINDOW(app.window), 1160, 750);
    gtk_widget_set_size_request(app.window, 1000, 690);
    gtk_window_set_position(GTK_WINDOW(app.window), GTK_WIN_POS_CENTER);
    g_signal_connect(app.window, "destroy", G_CALLBACK(onWindowDestroy), nullptr);
    g_signal_connect(app.window, "key-press-event", G_CALLBACK(onWindowKeyPress), nullptr);

    // Main vertical layout: brand strip, top bar, content area, status bar.
    // The main box sits inside an overlay so the Guide can draw on top of it.
    app.overlay = gtk_overlay_new();
    gtk_container_add(GTK_CONTAINER(app.window), app.overlay);

    GtkWidget* mainBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(app.overlay), mainBox);

    GtkWidget* brandStrip = gtk_event_box_new();
    gtk_widget_set_size_request(brandStrip, -1, 4);
    addClass(brandStrip, "brand-strip");
    gtk_box_pack_start(GTK_BOX(mainBox), brandStrip, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(mainBox), buildTopBar(), FALSE, FALSE, 0);

    // Content area: slots on the left, input panels on the right.
    GtkWidget* content = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_widget_set_margin_start(content, 18);
    gtk_widget_set_margin_end(content, 18);
    gtk_widget_set_margin_top(content, 16);
    gtk_widget_set_margin_bottom(content, 16);
    gtk_widget_set_vexpand(content, TRUE);
    gtk_box_pack_start(GTK_BOX(mainBox), content, TRUE, TRUE, 0);

    app.slotsArea = buildSlotsArea();
    gtk_box_pack_start(GTK_BOX(content), app.slotsArea, TRUE, TRUE, 0);

    GtkWidget* sideColumn = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_widget_set_size_request(sideColumn, 350, -1);
    gtk_box_pack_start(GTK_BOX(content), sideColumn, FALSE, FALSE, 0);
    app.parkPanel = buildParkPanel();
    app.removePanel = buildRemovePanel();
    gtk_box_pack_start(GTK_BOX(sideColumn), app.parkPanel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sideColumn), app.removePanel, FALSE, FALSE, 0);

    app.statusBar = buildStatusBar();
    gtk_box_pack_start(GTK_BOX(mainBox), app.statusBar, FALSE, FALSE, 0);

    // Build the two popups (they stay hidden until needed).
    buildGuideWindow();
    buildTeamWindow();

    // Fill the slot cards for the first time and attach the CSS colors.
    app.selectedSlot = 0;
    app.tourVisible = false;
    refreshSlots();

    gtk_widget_show_all(app.window);

    // The guided walkthrough pops up automatically every time the app starts.
    openGuide();

    gtk_main();
    return 0;
}
