#ifndef DATA_H_
#define DATA_H_

#include "glib.h"
#include "glibconfig.h"
#include <gtk/gtk.h>

#define CONFIG_PATH "./assets/config.ini"

typedef struct {
    GtkWidget *window;
    GtkWidget *timerLabel;

    GtkWidget *grid;
    GtkWidget *settingsGrid;
    GtkWidget *alarmGrid;

    GtkWidget *playButton;
    GtkWidget *focusButton;
    GtkWidget *breakButton;
    GtkWidget *resetButton;
    GtkWidget *settingsButton;

    GtkWidget *alarmHeaderBar;
    GtkWidget *alarmTitleLabel;
    GtkWidget *alarmLabel;
    GtkWidget *alarmSwitchButton;
    GtkWidget *alarmCloseButton;

    GtkWidget *settingsHeaderBar;
    GtkWidget *settingsHeaderLayout;
    GtkWidget *closeSettingsButton;
    GtkWidget *applySettingsButton;

    GtkWidget *focusSpinButton;
    GtkWidget *breakSpinButton;

    GtkWidget *focusSettingLabel;
    GtkWidget *breakSettingLabel;
    GtkWidget *settingsTitleLabel;

    GtkWidget *overlay;
    GtkMediaStream *alarm;

    gint64 target;
    gint64 remainingTotalS;
    gint64 remainingM;
    gint64 remainingS;
    guint64 sourceID;
    gboolean isFirstClick;
    gboolean isFocusMode;

    gint64 FOCUS_M;
    gint64 BREAK_M;
    GKeyFile *configFile;


} AppData;

typedef struct {
    gint64 target;
    gint64 remainingTotalS;
    gint64 remainingM;
    gint64 remainingS;
    guint64 sourceID;
    gboolean isFirstClick;
    gboolean isFocusMode;
}TimerState;

typedef struct {
    gint64 FOCUS_M;
    gint64 BREAK_M;
    GKeyFile *configFile;
} AppConfig;

AppConfig* load_app_settings();

#endif // DATA_H_

