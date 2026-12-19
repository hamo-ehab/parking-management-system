#pragma once
#include <gtk/gtk.h>

// Adds one CSS class to a widget.
void addClass(GtkWidget* widget, const char* name);

// Creates a label with a CSS class.
GtkWidget* makeLabel(const char* text, const char* styleClass);

// Creates a button with a CSS class and an optional click callback.
GtkWidget* makeButton(const char* text, const char* styleClass, GCallback onClick);

// Starts the GTK3 desktop application (creates the window and runs the main loop).
// Returns 0 when the app closes normally, or 1 if the GUI could not start.
int runParkingApp(int argc, char* argv[]);
