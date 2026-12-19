// Temporary GUI self-test harness (not part of the project deliverable).
// It drives the real GUI action functions programmatically and checks results.
#include <gtk/gtk.h>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "AppState.h"
#include "ParkingGui.h"
#include "Dialogs.h"

using namespace std;

// Functions implemented in gui/ParkingGui.cpp (external linkage).
void parkVehicleFromInputs();
void removeVehicleFromInputs();
GtkWidget* buildLogoImage();

// Functions implemented in gui/Dialogs.cpp (external linkage, not all in Dialogs.h).
gboolean onGuideDelete(GtkWidget* widget, GdkEvent* event, gpointer data);
void onGuideNextClicked(GtkWidget* widget, gpointer data);
void onGuideSkipClicked(GtkWidget* widget, gpointer data);
gboolean onTeamDelete(GtkWidget* widget, GdkEvent* event, gpointer data);
void onTeamCloseClicked(GtkWidget* widget, gpointer data);

// Guide tables implemented in gui/Dialogs.cpp.
extern const char* GUIDE_TITLES[];
extern const char* GUIDE_TEXTS[];

static int totalChecks = 0;
static int failedChecks = 0;

void check(bool ok, const string& what) {
    totalChecks++;
    if (!ok) {
        failedChecks++;
        printf("FAIL: %s\n", what.c_str());
    } else {
        printf("ok:   %s\n", what.c_str());
    }
}

string labelText(GtkWidget* widget) {
    if (widget == nullptr) return "";
    if (!GTK_IS_LABEL(widget)) return "";
    const char* t = gtk_label_get_text(GTK_LABEL(widget));
    return t ? string(t) : string("");
}

string buttonText(GtkWidget* widget) {
    if (widget == nullptr || !GTK_IS_BUTTON(widget)) return "";
    const char* t = gtk_button_get_label(GTK_BUTTON(widget));
    return t ? string(t) : string("");
}

string statusText() {
    return labelText(app.statusLabel);
}

bool hasClass(GtkWidget* widget, const char* name) {
    return gtk_style_context_has_class(gtk_widget_get_style_context(widget), name);
}

void collectLabels(GtkWidget* widget, vector<string>& out) {
    if (widget == nullptr) return;
    if (GTK_IS_LABEL(widget)) {
        out.push_back(labelText(widget));
    }
    if (GTK_IS_CONTAINER(widget)) {
        GList* children = gtk_container_get_children(GTK_CONTAINER(widget));
        for (GList* item = children; item != nullptr; item = item->next) {
            collectLabels(GTK_WIDGET(item->data), out);
        }
        g_list_free(children);
    }
}

void countImages(GtkWidget* widget, int& count) {
    if (widget == nullptr) return;
    if (GTK_IS_IMAGE(widget)) {
        count++;
    }
    if (GTK_IS_CONTAINER(widget)) {
        GList* children = gtk_container_get_children(GTK_CONTAINER(widget));
        for (GList* item = children; item != nullptr; item = item->next) {
            countImages(GTK_WIDGET(item->data), count);
        }
        g_list_free(children);
    }
}

bool vectorHas(const vector<string>& items, const string& want) {
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i] == want) return true;
    }
    return false;
}

void parkWith(const string& plate, int typeIndex, int entryHour, bool typeHourByText) {
    gtk_entry_set_text(GTK_ENTRY(app.plateEntry), plate.c_str());
    gtk_combo_box_set_active(GTK_COMBO_BOX(app.typeCombo), typeIndex);
    if (typeHourByText) {
        gtk_entry_set_text(GTK_ENTRY(app.entryHourSpin), to_string(entryHour).c_str());
    } else {
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(app.entryHourSpin), entryHour);
    }
    parkVehicleFromInputs();
}

void removeWith(const string& target, int exitHour, bool typeHourByText) {
    gtk_entry_set_text(GTK_ENTRY(app.removeTargetEntry), target.c_str());
    if (typeHourByText) {
        gtk_entry_set_text(GTK_ENTRY(app.exitHourSpin), to_string(exitHour).c_str());
    } else {
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(app.exitHourSpin), exitHour);
    }
    removeVehicleFromInputs();
}

void expectStatus(const string& expected, const char* styleClass, const string& label) {
    bool textOk = statusText() == expected;
    check(textOk, label + " (status text)");
    if (!textOk) {
        printf("      got:    [%s]\n      wanted: [%s]\n", statusText().c_str(), expected.c_str());
    }
    check(hasClass(app.statusLabel, styleClass), label + " (status class)");
}

gboolean runTests(gpointer data) {
    (void)data;
    printf("=== GUI self-test on the real application code ===\n");

    // ---------- Startup state ----------
    check(app.window != nullptr, "main window exists");
    check(string(gtk_window_get_title(GTK_WINDOW(app.window))) == "Parking Management System",
          "main window title");
    check(gtk_widget_get_visible(app.window), "main window is visible");
    check(app.lot.getAvailableSlots() == 10, "lot starts with 10 free slots");
    check(labelText(app.countLabel) == "Available slots: 10 / 10", "initial counter text");
    check(app.lot.getSlotInfo(1) == "Empty", "slot 1 starts empty");
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (!hasClass(app.slotCards[i], "slot-empty") || hasClass(app.slotCards[i], "slot-occupied")) {
            check(false, "slot " + to_string(i + 1) + " starts with slot-empty class");
        }
    }
    check(true, "all 10 slot cards start with slot-empty class");

    // ---------- ECU logo in the header ----------
    int imageCount = 0;
    countImages(app.window, imageCount);
    check(imageCount == 1, "header contains exactly one GtkImage (the ECU logo)");
    GtkWidget* logo = buildLogoImage();
    check(GTK_IS_IMAGE(logo), "ECU logo loads as a GtkImage (not the fallback badge)");
    if (GTK_IS_IMAGE(logo)) {
        check(gtk_image_get_storage_type(GTK_IMAGE(logo)) == GTK_IMAGE_PIXBUF, "logo is a pixbuf image");
        GdkPixbuf* logoBuf = gtk_image_get_pixbuf(GTK_IMAGE(logo));
        check(logoBuf != nullptr, "logo pixbuf loaded from gui/assets/ecu-logo.png");
        if (logoBuf != nullptr) {
            int w = gdk_pixbuf_get_width(logoBuf);
            int h = gdk_pixbuf_get_height(logoBuf);
            printf("      logo pixbuf size: %dx%d\n", w, h);
            check(h == 40 && w == 96, "logo scaled to 96x40 px (40 px high, real proportions)");
        }
    }

    // ---------- Guide popup (auto-opened, 6 steps) ----------
    check(gtk_widget_get_visible(app.guideWindow), "Guide popup auto-opens at startup");
    check(labelText(app.guideStepLabel) == "Step 1 of 6", "guide starts at Step 1 of 6");
    check(labelText(app.guideTitleLabel) == "Parking Slots", "guide step 1 title");
    check(labelText(app.guideTextLabel) == GUIDE_TEXTS[0], "guide step 1 text");
    check(buttonText(app.guideNextButton) == "Next", "guide button says Next on step 1");

    const char* expectedTitles[6] = {
        "Parking Slots", "Park a Vehicle", "Remove & Pay",
        "Fees and Status Bar", "Guide and Team Buttons", "You Are Ready"
    };
    for (int step = 1; step < 6; step++) {
        onGuideNextClicked(nullptr, nullptr);
        check(labelText(app.guideStepLabel) == "Step " + to_string(step + 1) + " of 6",
              "guide advances to step " + to_string(step + 1));
        check(labelText(app.guideTitleLabel) == expectedTitles[step],
              "guide step " + to_string(step + 1) + " title");
        check(labelText(app.guideTextLabel) == GUIDE_TEXTS[step],
              "guide step " + to_string(step + 1) + " text");
    }
    check(buttonText(app.guideNextButton) == "Finish", "last step button says Finish");
    check(string(GUIDE_TITLES[0]) == "Parking Slots", "guide table linked");
    onGuideNextClicked(nullptr, nullptr);
    check(!gtk_widget_get_visible(app.guideWindow), "Finish closes the guide");

    onGuideButtonClicked(nullptr, nullptr);
    check(gtk_widget_get_visible(app.guideWindow), "Guide button reopens the guide");
    check(labelText(app.guideStepLabel) == "Step 1 of 6", "reopened guide starts from step 1");
    gboolean closeHandled = onGuideDelete(nullptr, nullptr, nullptr);
    check(closeHandled == TRUE && !gtk_widget_get_visible(app.guideWindow),
          "window X hides the guide without destroying it");
    onGuideButtonClicked(nullptr, nullptr);
    onGuideSkipClicked(nullptr, nullptr);
    check(!gtk_widget_get_visible(app.guideWindow), "Skip closes the guide");

    // ---------- Park Vehicle validation ----------
    parkWith("!", 0, 8, false);
    check(statusText().find("Invalid plate.") == 0, "invalid plate is rejected");
    check(hasClass(app.statusLabel, "status-error"), "invalid plate sets error style");
    check(app.lot.getAvailableSlots() == 10, "invalid plate does not use a slot");

    parkWith("123-456", 0, 8, false);
    check(statusText().find("Invalid plate.") == 0, "plate without letters is rejected");

    parkWith("  abc-123  ", 0, 8, false);
    expectStatus("Car ABC-123 parked in Slot 1 (entry hour 8).", "status-ok", "park Car ABC-123");
    check(app.lot.getSlotInfo(1) == "ABC-123 (Car, entry hour 8)", "slot 1 description");
    check(labelText(app.slotInfoLabels[0]) == "ABC-123 (Car, entry hour 8)", "slot 1 card label");
    check(hasClass(app.slotCards[0], "slot-occupied") && !hasClass(app.slotCards[0], "slot-empty"),
          "slot 1 card becomes occupied");
    check(labelText(app.countLabel) == "Available slots: 9 / 10", "counter shows 9 / 10");
    check(string(gtk_entry_get_text(GTK_ENTRY(app.plateEntry))) == "", "plate entry clears after park");

    parkWith("moto-1", 1, 9, true);
    expectStatus("Motorcycle MOTO-1 parked in Slot 2 (entry hour 9).", "status-ok", "park Motorcycle MOTO-1 with typed hour");
    check(app.lot.getSlotInfo(2) == "MOTO-1 (Motorcycle, entry hour 9)", "slot 2 description");
    check(labelText(app.slotInfoLabels[1]) == "MOTO-1 (Motorcycle, entry hour 9)", "slot 2 card label");
    check(hasClass(app.slotCards[1], "slot-occupied"), "slot 2 card becomes occupied");
    check(labelText(app.countLabel) == "Available slots: 8 / 10", "counter shows 8 / 10");

    // ---------- Duplicate plate and full lot ----------
    parkWith("ABC-123", 0, 8, false);
    expectStatus("Plate ABC-123 is already parked in Slot 1.", "status-error", "duplicate plate rejected");
    check(app.lot.getAvailableSlots() == 8, "duplicate plate does not use a slot");

    for (int n = 3; n <= 10; n++) {
        string plate = "CAR-" + to_string(n);
        parkWith(plate, 0, 8, false);
        string want = "Car " + plate + " parked in Slot " + to_string(n) + " (entry hour 8).";
        if (statusText() != want) {
            check(false, "fill slot " + to_string(n) + ": got [" + statusText() + "]");
        }
    }
    check(app.lot.getAvailableSlots() == 0, "all 10 slots filled");
    check(labelText(app.countLabel) == "Available slots: 0 / 10", "counter shows 0 / 10");
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (!hasClass(app.slotCards[i], "slot-occupied")) {
            check(false, "slot " + to_string(i + 1) + " should be occupied");
        }
    }
    check(true, "all 10 slot cards are occupied");

    parkWith("EXTRA-1", 0, 8, false);
    expectStatus("The parking lot is full. Remove a vehicle first.", "status-error", "full lot rejected");
    check(app.lot.getAvailableSlots() == 0, "full lot stays full");

    // ---------- Remove & Pay validation ----------
    removeWith("", 10, false);
    expectStatus("Please type a slot number (1-10) or a plate number.", "status-error", "empty remove input rejected");

    removeWith("11", 10, false);
    expectStatus("Slot number must be from 1 to 10.", "status-error", "slot 11 rejected");

    removeWith("0", 10, false);
    expectStatus("Slot number must be from 1 to 10.", "status-error", "slot 0 rejected");

    removeWith("010", 10, false);
    expectStatus("Slot number must be from 1 to 10.", "status-error", "slot 010 rejected");

    removeWith("abc", 10, false);
    expectStatus("No vehicle with plate ABC is parked here.", "status-error", "unknown plate rejected");

    removeWith("1", 5, false);
    expectStatus("Exit hour cannot be before the entry hour. The vehicle was not removed.",
                 "status-error", "exit hour before entry hour rejected");
    check(app.lot.getSlotInfo(1) == "ABC-123 (Car, entry hour 8)", "failed removal keeps vehicle in slot 1");
    check(app.lot.getAvailableSlots() == 0, "failed removal keeps lot full");

    // ---------- Remove & Pay by slot and by plate ----------
    removeWith("1", 10, false);
    expectStatus("Removed ABC-123 (Car, entry hour 8) from Slot 1. Charged 2 hour(s). Fee: 20.00 EGP.",
                 "status-ok", "remove slot 1 (Car, 2 hours, 20.00 EGP)");
    check(app.lot.getSlotInfo(1) == "Empty", "slot 1 is empty after removal");
    check(labelText(app.slotInfoLabels[0]) == "Empty", "slot 1 card says Empty");
    check(hasClass(app.slotCards[0], "slot-empty") && !hasClass(app.slotCards[0], "slot-occupied"),
          "slot 1 card returns to green/empty style");
    check(labelText(app.countLabel) == "Available slots: 1 / 10", "counter shows 1 / 10");
    check(string(gtk_entry_get_text(GTK_ENTRY(app.removeTargetEntry))) == "", "remove entry clears");

    removeWith("moto-1", 9, false);
    expectStatus("Removed MOTO-1 (Motorcycle, entry hour 9) from Slot 2. Charged 1 hour(s). Fee: 5.00 EGP.",
                 "status-ok", "remove by plate MOTO-1 (minimum 1 hour, 5.00 EGP)");
    check(hasClass(app.slotCards[1], "slot-empty"), "slot 2 card returns to empty style");

    removeWith("car-3", 12, true);
    expectStatus("Removed CAR-3 (Car, entry hour 8) from Slot 3. Charged 4 hour(s). Fee: 40.00 EGP.",
                 "status-ok", "remove by plate CAR-3 with typed exit hour 12 (40.00 EGP)");
    check(hasClass(app.slotCards[2], "slot-empty"), "slot 3 card returns to empty style");

    removeWith("1", 12, false);
    expectStatus("Slot 1 is already empty.", "status-error", "removing an empty slot rejected");

    removeWith(" 10 ", 12, false);
    expectStatus("Removed CAR-10 (Car, entry hour 8) from Slot 10. Charged 4 hour(s). Fee: 40.00 EGP.",
                 "status-ok", "remove slot 10 with spaces around the number (40.00 EGP)");
    check(hasClass(app.slotCards[9], "slot-empty"), "slot 10 card returns to empty style");

    removeWith("CAR-4", 8, false);
    expectStatus("Removed CAR-4 (Car, entry hour 8) from Slot 4. Charged 1 hour(s). Fee: 10.00 EGP.",
                 "status-ok", "remove by plate CAR-4 with same entry/exit hour (10.00 EGP)");

    check(labelText(app.countLabel) == "Available slots: 5 / 10", "counter shows 5 / 10 at end");

    // ---------- Team popup ----------
    check(!gtk_widget_get_visible(app.teamWindow), "Team popup starts hidden");
    onTeamButtonClicked(nullptr, nullptr);
    check(gtk_widget_get_visible(app.teamWindow), "Team button opens the popup");
    check(string(gtk_window_get_title(GTK_WINDOW(app.teamWindow))) == "Our Team - Parking Management System",
          "Team popup title");

    vector<string> teamLabels;
    collectLabels(app.teamWindow, teamLabels);
    const char* required[] = {
        "Parking Management System Team",
        "TEAM LEADER",
        "Muhammad Ehab Mus'ad Al-Hussaini",
        "692500788",
        "TEAM MEMBERS",
        "Mostafa Mohamed Hassaan Abdelhafez Hassaan",
        "692600475",
        "Omar Ahmed Kamal Mohamed Ali",
        "692500552",
        "Helmy Abobakr Nagy Mohamed Metwaly",
        "692500369",
        "Mohamed Aboubakr Tawfik Ahmed Youssef",
        "692500030",
        "Close"
    };
    for (int i = 0; i < (int)(sizeof(required) / sizeof(required[0])); i++) {
        check(vectorHas(teamLabels, required[i]), string("Team popup shows: ") + required[i]);
    }
    onTeamCloseClicked(nullptr, nullptr);
    check(!gtk_widget_get_visible(app.teamWindow), "Close button hides the Team popup");
    onTeamButtonClicked(nullptr, nullptr);
    gboolean teamHandled = onTeamDelete(nullptr, nullptr, nullptr);
    check(teamHandled == TRUE && !gtk_widget_get_visible(app.teamWindow),
          "window X hides the Team popup");

    printf("=== RESULT: %d checks, %d failed ===\n", totalChecks, failedChecks);
    gtk_main_quit();
    return FALSE;
}

// Demo mode for capturing screenshots without any synthetic input.
static bool demoTeam = false;
static bool demoGuide = false;

gboolean runDemo(gpointer data) {
    (void)data;
    if (demoGuide) {
        for (int i = 1; i < 6; i++) {
            onGuideNextClicked(nullptr, nullptr);
        }
        printf("DEMO_READY\n");
        fflush(stdout);
        return FALSE;
    }
    onGuideSkipClicked(nullptr, nullptr);
    parkWith("ABC-123", 0, 8, false);
    parkWith("MOTO-1", 1, 9, false);
    parkWith("CAR-777", 0, 10, false);
    gtk_entry_set_text(GTK_ENTRY(app.plateEntry), "NEW-99");
    gtk_entry_set_text(GTK_ENTRY(app.removeTargetEntry), "2");
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(app.exitHourSpin), 12);
    if (demoTeam) {
        onTeamButtonClicked(nullptr, nullptr);
    }
    printf("DEMO_READY\n");
    fflush(stdout);
    return FALSE;
}

int main(int argc, char* argv[]) {
    bool demo = false;
    for (int i = 1; i < argc; i++) {
        if (string(argv[i]) == "--demo") demo = true;
        if (string(argv[i]) == "--demo-team") { demo = true; demoTeam = true; }
        if (string(argv[i]) == "--demo-guide") { demo = true; demoGuide = true; }
    }
    if (demo) {
        g_timeout_add(700, runDemo, nullptr);
        runParkingApp(argc, argv);
        return 0;
    }
    g_timeout_add(500, runTests, nullptr);
    runParkingApp(argc, argv);
    return failedChecks;
}
