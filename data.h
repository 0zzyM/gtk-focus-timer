#ifndef DATA_H_
#define DATA_H_

#include "glib.h"
#include <gtk/gtk.h>

typedef struct {
    GtkWidget *timerLabel;
    GtkWidget *playButton;
    GtkWidget *resetButton;
    GtkWidget *settingsGrid;
    GtkWidget *grid;
    GtkWidget *focusSpinButton;
    GtkWidget *breakSpinButton;
    gint64 FOCUS_M;
    gint64 BREAK_M;
    GtkWidget *overlay;
    GtkMediaStream *alarm;
    GKeyFile *configFile;
} appData;

#endif // DATA_H_
