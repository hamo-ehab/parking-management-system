#pragma once
#include <gtk/gtk.h>

// Builds the Guide popup window (created once, then shown and hidden as needed).
void buildGuideWindow();

// Shows the Guide popup starting from Step 1.
void openGuide();

// Builds the Team popup window (created once, then shown and hidden as needed).
void buildTeamWindow();

// Button callbacks used by the top bar (implemented in Dialogs.cpp).
void onGuideButtonClicked(GtkWidget* widget, gpointer data);
void onTeamButtonClicked(GtkWidget* widget, gpointer data);
