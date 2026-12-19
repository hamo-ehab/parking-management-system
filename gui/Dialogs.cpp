// Guide tour (drawn on top of the main window) and Team popup.
#include "Dialogs.h"
#include "ParkingGui.h"
#include "AppState.h"
#include <string>

using namespace std;

// ---------- Guide text (one title and one text for each step) ----------

const int GUIDE_STEP_COUNT = 6;

const char* GUIDE_TITLES[GUIDE_STEP_COUNT] = {
    "Parking Slots",
    "Park a Vehicle",
    "Remove & Pay",
    "Fees and Status Bar",
    "Guide, Team and Presentation",
    "You Are Ready"
};

const char* GUIDE_TEXTS[GUIDE_STEP_COUNT] = {
    "The left side shows all 10 parking slots. A GREEN card is an empty slot. "
    "A RED card is occupied and shows the plate number, the vehicle type and the entry hour. "
    "Click a slot card to select it: a red slot fills Remove & Pay for you, "
    "and a green slot becomes the parking place for the next car.",

    "In the Park Vehicle panel, type a plate number (for example ABC-123), "
    "choose Car or Motorcycle, set the entry hour from 0 to 23, then click Park Vehicle. "
    "If you selected a free slot, the car parks in that slot; otherwise it takes the first free slot.",

    "In the Remove & Pay panel, type the slot number (1 to 10) or the plate number, "
    "set the exit hour, then click Remove & Pay. The fee is calculated automatically.",

    "Cars cost 10 EGP per hour and Motorcycles cost 5 EGP per hour. The minimum charge is 1 hour. "
    "The bottom bar shows the result of the last action and the number of free slots.",

    "Click Guide at the top any time to replay this tour. "
    "Click Team to open the popup with the team leader and all team members. "
    "Click Presentation or press F5 to open the project slides in your browser.",

    "That is everything! Click Finish or Skip to close this guide, then park your first vehicle. "
    "Green cards are free slots waiting for a vehicle."
};

// ---------- Team information ----------

// One person in the Team popup.
struct TeamMember {
    const char* name;
    const char* id;
};

const TeamMember TEAM_LEADER = {
    "Muhammad Ehab Mus'ad Al-Hussaini",
    "692500788"
};

const int TEAM_MEMBER_COUNT = 4;

const TeamMember TEAM_MEMBERS[TEAM_MEMBER_COUNT] = {
    { "Mostafa Mohamed Hassaan Abdelhafez Hassaan", "692600475" },
    { "Omar Ahmed Kamal Mohamed Ali", "692500552" },
    { "Helmy Abobakr Nagy Mohamed Metwaly", "692500369" },
    { "Mohamed Aboubakr Tawfik Ahmed Youssef", "692500030" }
};

// =====================================================================
//  GUIDE TOUR (SPOTLIGHT OVER THE MAIN WINDOW)
// =====================================================================

// Position of the highlighted part, in overlay coordinates.
// These values are refreshed by updateTourLayout().
bool tourHasTarget = false;
int tourX = 0;
int tourY = 0;
int tourW = 0;
int tourH = 0;

// A simple value of PI (M_PI is not always available in C++11).
const double PI = 3.14159265358979323846;

// Adds a rounded rectangle path to the cairo drawing context.
void addRoundedRect(cairo_t* cr, double x, double y, double w, double h, double r) {
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - r, y + r, r, -PI / 2, 0);
    cairo_arc(cr, x + w - r, y + h - r, r, 0, PI / 2);
    cairo_arc(cr, x + r, y + h - r, r, PI / 2, PI);
    cairo_arc(cr, x + r, y + r, r, PI, 3 * PI / 2);
    cairo_close_path(cr);
}

// Draws the dark layer over the window, leaving a rounded hole around the target part.
// This widget has no window of its own, so it draws directly on the main window:
// the hole is simply not painted, and the real widgets stay visible inside it.
gboolean onTourDraw(GtkWidget* widget, cairo_t* cr, gpointer data) {
    (void)data;
    double windowW = gtk_widget_get_allocated_width(widget);
    double windowH = gtk_widget_get_allocated_height(widget);

    cairo_set_source_rgba(cr, 0.02, 0.03, 0.05, 0.62);

    // No target: darken the whole window.
    if (!tourHasTarget) {
        cairo_paint(cr);
        return FALSE;
    }

    double pad = 6;
    double x = tourX - pad;
    double y = tourY - pad;
    double w = tourW + pad * 2;
    double h = tourH + pad * 2;

    // Fill the whole window except the rounded hole (even-odd rule).
    cairo_rectangle(cr, 0, 0, windowW, windowH);
    addRoundedRect(cr, x, y, w, h, 12);
    cairo_set_fill_rule(cr, CAIRO_FILL_RULE_EVEN_ODD);
    cairo_fill(cr);

    // Soft white ring around the highlighted part.
    cairo_set_fill_rule(cr, CAIRO_FILL_RULE_WINDING);
    addRoundedRect(cr, x, y, w, h, 12);
    cairo_set_source_rgba(cr, 1, 1, 1, 0.95);
    cairo_set_line_width(cr, 3);
    cairo_stroke(cr);

    return FALSE;
}

// Returns the widget that the current step highlights (nullptr = no highlight).
GtkWidget* tourTargetForStep(int step) {
    if (step == 0) return app.slotsArea;
    if (step == 1) return app.parkPanel;
    if (step == 2) return app.removePanel;
    if (step == 3) return app.statusBar;
    if (step == 4) return app.topButtons;
    return nullptr;
}

// Moves the white step card near the highlighted part and updates the hole.
void updateTourLayout() {
    if (!app.tourVisible) {
        return;
    }

    int overlayW = gtk_widget_get_allocated_width(app.overlay);
    int overlayH = gtk_widget_get_allocated_height(app.overlay);

    // Find the highlighted part and its position inside the overlay.
    GtkWidget* target = tourTargetForStep(app.guideStep);
    tourHasTarget = false;

    if (target != nullptr) {
        int tx = 0;
        int ty = 0;
        gtk_widget_translate_coordinates(target, app.overlay, 0, 0, &tx, &ty);
        tourX = tx;
        tourY = ty;
        tourW = gtk_widget_get_allocated_width(target);
        tourH = gtk_widget_get_allocated_height(target);
        tourHasTarget = true;
    }

    gtk_widget_queue_draw(app.tourDim);

    // Size of the white card.
    int cardW = 0;
    int cardH = 0;
    gtk_widget_get_preferred_width(app.tourCard, &cardW, nullptr);
    gtk_widget_get_preferred_height(app.tourCard, &cardH, nullptr);

    // Put the card below the highlighted part, or above it if there is no room.
    int x = 0;
    int y = 0;
    if (tourHasTarget) {
        x = tourX + tourW / 2 - cardW / 2;
        y = tourY + tourH + 14;
        if (y + cardH > overlayH - 12) {
            y = tourY - cardH - 14;
        }
    } else {
        // No target: center the card in the middle of the window.
        x = (overlayW - cardW) / 2;
        y = (overlayH - cardH) / 2;
    }

    // Keep the card inside the window.
    if (x < 12) {
        x = 12;
    }
    if (x + cardW > overlayW - 12) {
        x = overlayW - cardW - 12;
    }
    if (y < 12) {
        y = 12;
    }
    if (y + cardH > overlayH - 12) {
        y = overlayH - cardH - 12;
    }

    gtk_widget_set_halign(app.tourCard, GTK_ALIGN_START);
    gtk_widget_set_valign(app.tourCard, GTK_ALIGN_START);
    gtk_widget_set_margin_start(app.tourCard, x);
    gtk_widget_set_margin_top(app.tourCard, y);
}

// Shows the text of the current guide step.
void showGuideStep() {
    string stepText = "Step " + to_string(app.guideStep + 1) + " of " + to_string(GUIDE_STEP_COUNT);
    gtk_label_set_text(GTK_LABEL(app.guideStepLabel), stepText.c_str());
    gtk_label_set_text(GTK_LABEL(app.guideTitleLabel), GUIDE_TITLES[app.guideStep]);
    gtk_label_set_text(GTK_LABEL(app.guideTextLabel), GUIDE_TEXTS[app.guideStep]);

    if (app.guideStep == GUIDE_STEP_COUNT - 1) {
        gtk_button_set_label(GTK_BUTTON(app.guideNextButton), "Finish");
    } else {
        gtk_button_set_label(GTK_BUTTON(app.guideNextButton), "Next");
    }

    updateTourLayout();
}

// Hides the tour (used by Skip and Finish).
void hideTour() {
    app.tourVisible = false;
    gtk_widget_hide(app.tourCard);
    gtk_widget_hide(app.tourDim);
}

// "Next" goes to the next step. On the last step it closes the tour.
void onGuideNextClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    if (app.guideStep < GUIDE_STEP_COUNT - 1) {
        app.guideStep++;
        showGuideStep();
        gtk_widget_grab_focus(app.guideNextButton);
    } else {
        hideTour();
    }
}

// "Skip" closes the tour immediately.
void onGuideSkipClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    hideTour();
}

// Opens the tour from Step 1 (used at startup and by the Guide button).
void openGuide() {
    app.guideStep = 0;
    app.tourVisible = true;
    gtk_widget_show(app.tourDim);
    gtk_widget_show_all(app.tourCard);
    showGuideStep();
    gtk_widget_grab_focus(app.guideNextButton);
}

// Called when the "Guide" button in the top bar is clicked.
void onGuideButtonClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    openGuide();
}

// Called when the window is resized: keep the tour in the right place.
gboolean onWindowConfigure(GtkWidget* widget, GdkEvent* event, gpointer data) {
    (void)widget;
    (void)event;
    (void)data;
    updateTourLayout();
    return FALSE;
}

// Builds the tour layer once: a dark drawing area and a small white card.
// Both are placed on top of the main window content.
void buildGuideWindow() {
    // Dark layer with the clear hole. A GtkFixed has no GTK window of its own,
    // so its drawing is painted directly on top of the main window content.
    app.tourDim = gtk_fixed_new();
    gtk_widget_set_hexpand(app.tourDim, TRUE);
    gtk_widget_set_vexpand(app.tourDim, TRUE);
    gtk_widget_set_halign(app.tourDim, GTK_ALIGN_FILL);
    gtk_widget_set_valign(app.tourDim, GTK_ALIGN_FILL);
    g_signal_connect(app.tourDim, "draw", G_CALLBACK(onTourDraw), nullptr);
    gtk_overlay_add_overlay(GTK_OVERLAY(app.overlay), app.tourDim);
    gtk_widget_hide(app.tourDim);

    // Small white card with the step text and the Skip / Next buttons.
    app.tourCard = gtk_event_box_new();
    addClass(app.tourCard, "tour-card");
    gtk_widget_set_halign(app.tourCard, GTK_ALIGN_START);
    gtk_widget_set_valign(app.tourCard, GTK_ALIGN_START);

    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_size_request(box, 400, -1);
    gtk_widget_set_margin_start(box, 22);
    gtk_widget_set_margin_end(box, 22);
    gtk_widget_set_margin_top(box, 18);
    gtk_widget_set_margin_bottom(box, 18);
    gtk_container_add(GTK_CONTAINER(app.tourCard), box);

    // Small "Step 1 of 6" line.
    app.guideStepLabel = makeLabel("Step 1 of 6", "guide-step");
    gtk_label_set_xalign(GTK_LABEL(app.guideStepLabel), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), app.guideStepLabel, FALSE, FALSE, 0);

    // Step title.
    app.guideTitleLabel = makeLabel("", "guide-title");
    gtk_label_set_xalign(GTK_LABEL(app.guideTitleLabel), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), app.guideTitleLabel, FALSE, FALSE, 0);

    // Step explanation text.
    app.guideTextLabel = makeLabel("", "guide-text");
    gtk_label_set_line_wrap(GTK_LABEL(app.guideTextLabel), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(app.guideTextLabel), 44);
    gtk_label_set_xalign(GTK_LABEL(app.guideTextLabel), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), app.guideTextLabel, FALSE, FALSE, 0);

    // Bottom row: Skip on the left, Next/Finish on the right.
    GtkWidget* buttonRow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_margin_top(buttonRow, 4);
    gtk_box_pack_start(GTK_BOX(box), buttonRow, FALSE, FALSE, 0);

    GtkWidget* skipButton = makeButton("Skip", "ghost-button", G_CALLBACK(onGuideSkipClicked));
    gtk_box_pack_start(GTK_BOX(buttonRow), skipButton, FALSE, FALSE, 0);

    app.guideNextButton = makeButton("Next", "primary-button", G_CALLBACK(onGuideNextClicked));
    gtk_box_pack_end(GTK_BOX(buttonRow), app.guideNextButton, FALSE, FALSE, 0);

    gtk_overlay_add_overlay(GTK_OVERLAY(app.overlay), app.tourCard);
    gtk_widget_hide(app.tourCard);

    // Keep the tour in place when the window size changes.
    g_signal_connect(app.window, "configure-event", G_CALLBACK(onWindowConfigure), nullptr);
}

// =====================================================================
//  TEAM POPUP
// =====================================================================

// Hides the team window when its close button (X) is clicked.
gboolean onTeamDelete(GtkWidget* widget, GdkEvent* event, gpointer data) {
    (void)widget;
    (void)event;
    (void)data;
    gtk_widget_hide(app.teamWindow);
    return TRUE;
}

// Called when the "Close" button inside the Team popup is clicked.
void onTeamCloseClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    gtk_widget_hide(app.teamWindow);
}

// Called when the "Team" button in the top bar is clicked.
void onTeamButtonClicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    (void)data;
    gtk_widget_show_all(app.teamWindow);
    gtk_window_present(GTK_WINDOW(app.teamWindow));
}

// Adds one person row (name on the left, ID on the right) to a box.
// rowClass is "leader-card" for the leader or "member-row" for a member.
void addPersonRow(GtkWidget* parentBox, const TeamMember& member, const char* rowClass) {
    GtkWidget* rowBox = gtk_event_box_new();
    addClass(rowBox, rowClass);
    gtk_box_pack_start(GTK_BOX(parentBox), rowBox, FALSE, FALSE, 0);

    GtkWidget* line = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    gtk_widget_set_margin_start(line, 14);
    gtk_widget_set_margin_end(line, 14);
    gtk_widget_set_margin_top(line, 10);
    gtk_widget_set_margin_bottom(line, 10);
    gtk_container_add(GTK_CONTAINER(rowBox), line);

    // Full name (can wrap to a second line when it is long).
    GtkWidget* nameLabel = makeLabel(member.name, "member-name");
    gtk_label_set_line_wrap(GTK_LABEL(nameLabel), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(nameLabel), 38);
    gtk_label_set_xalign(GTK_LABEL(nameLabel), 0.0f);
    gtk_widget_set_hexpand(nameLabel, TRUE);
    gtk_box_pack_start(GTK_BOX(line), nameLabel, TRUE, TRUE, 0);

    // Student ID.
    GtkWidget* idLabel = makeLabel(member.id, "member-id");
    gtk_label_set_xalign(GTK_LABEL(idLabel), 1.0f);
    gtk_widget_set_valign(idLabel, GTK_ALIGN_CENTER);
    gtk_box_pack_end(GTK_BOX(line), idLabel, FALSE, FALSE, 0);
}

// Builds the Team popup window once. Later it is only shown and hidden.
void buildTeamWindow() {
    app.teamWindow = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(app.teamWindow), "Our Team - Parking Management System");
    gtk_window_set_transient_for(GTK_WINDOW(app.teamWindow), GTK_WINDOW(app.window));
    gtk_window_set_modal(GTK_WINDOW(app.teamWindow), TRUE);
    gtk_window_set_default_size(GTK_WINDOW(app.teamWindow), 560, -1);
    gtk_window_set_resizable(GTK_WINDOW(app.teamWindow), FALSE);
    gtk_window_set_position(GTK_WINDOW(app.teamWindow), GTK_WIN_POS_CENTER_ON_PARENT);
    gtk_widget_set_name(app.teamWindow, "team-window");
    g_signal_connect(app.teamWindow, "delete-event", G_CALLBACK(onTeamDelete), nullptr);

    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(box, 24);
    gtk_widget_set_margin_end(box, 24);
    gtk_widget_set_margin_top(box, 22);
    gtk_widget_set_margin_bottom(box, 22);
    gtk_container_add(GTK_CONTAINER(app.teamWindow), box);

    // Popup heading.
    GtkWidget* heading = makeLabel("Parking Management System Team", "team-heading");
    gtk_label_set_xalign(GTK_LABEL(heading), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), heading, FALSE, FALSE, 0);

    // Team leader.
    GtkWidget* leaderRole = makeLabel("TEAM LEADER", "team-role");
    gtk_label_set_xalign(GTK_LABEL(leaderRole), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), leaderRole, FALSE, FALSE, 0);
    addPersonRow(box, TEAM_LEADER, "leader-card");

    // Team members.
    GtkWidget* memberRole = makeLabel("TEAM MEMBERS", "team-role");
    gtk_label_set_xalign(GTK_LABEL(memberRole), 0.0f);
    gtk_widget_set_margin_top(memberRole, 6);
    gtk_box_pack_start(GTK_BOX(box), memberRole, FALSE, FALSE, 0);

    for (int i = 0; i < TEAM_MEMBER_COUNT; i++) {
        addPersonRow(box, TEAM_MEMBERS[i], "member-row");
    }

    // Close button at the bottom right.
    GtkWidget* closeButton = makeButton("Close", "primary-button", G_CALLBACK(onTeamCloseClicked));
    gtk_widget_set_halign(closeButton, GTK_ALIGN_END);
    gtk_widget_set_margin_top(closeButton, 6);
    gtk_box_pack_start(GTK_BOX(box), closeButton, FALSE, FALSE, 0);
}
