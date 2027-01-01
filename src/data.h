#ifndef DATA_H_
#define DATA_H_

#include "glib.h"
#include "glibconfig.h"
#include <gtk/gtk.h>

#define CONFIG_PATH "./assets/config.ini"

typedef struct {
    GtkWidget *window;
    GtkWidget *timerLabel;
    GtkWidget *playButton;
    GtkWidget *focusButton;
    GtkWidget *breakButton;
    GtkWidget *resetButton;
    GtkWidget *settingsGrid;
    GtkWidget *alarmGrid;
    GtkWidget *grid;
    GtkWidget *focusSpinButton;
    GtkWidget *breakSpinButton;
    GtkWidget *overlay;
    GtkMediaStream *alarm;
    GKeyFile *configFile;
    guint64 FOCUS_M;
    guint64 BREAK_M;
    gint64 target;
    gint64 remainingTotalS;
    gint64 remainingM;
    gint64 remainingS;
    guint64 sourceID;
    gboolean isFirstClick;
    gboolean isFocusMode;
} appData;


typedef struct {
    gint64 FOCUS_M;
    gint64 BREAK_M;
    GKeyFile *configFile;
} AppConfig;

AppConfig* load_app_settings();

#endif // DATA_H_
