#include "timer.h"
#include "data.h"
#include "glib.h"
#include "glibconfig.h"
#include <gtk/gtk.h>
#include <stdbool.h>
#include <stdint.h>

void close_settings( gpointer data) {
    appData *aD = data;
    gtk_widget_set_visible(aD->settingsGrid, false);
    gtk_widget_set_sensitive(GTK_WIDGET(aD->grid), true);
}


void reset_timer(gpointer data) {

    appData *aD = data;

    aD->isFirstClick = 1;
    if (aD->sourceID != 0) {
        g_source_remove(aD->sourceID);
        aD->sourceID = 0;
    }
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aD->playButton), 0);
    gtk_button_set_icon_name(GTK_BUTTON(aD->playButton), "media-playback-start-symbolic");
    gchar *new_label = g_strdup_printf(
        "%02ld:00", (aD->isFocusMode ? aD->FOCUS_M : aD->BREAK_M));

    gtk_label_set_text(GTK_LABEL(aD->timerLabel), new_label);
}

void set_focus_time(gpointer data) {
    appData *aD = data;
    gint64 new_focus_m =
        gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(aD->focusSpinButton));

    aD->FOCUS_M = new_focus_m;
    g_key_file_set_integer(aD->configFile, "USER SETTINGS", "FOCUS_M",
                           new_focus_m);
}

void set_break_time(gpointer data) {
    appData *aD = data;
    gint64 new_break_m =
        gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(aD->breakSpinButton));
    aD->BREAK_M = new_break_m;
    g_key_file_set_integer(aD->configFile, "USER SETTINGS", "BREAK_M",
                           new_break_m);
}

void apply_settings(GtkButton *apply_settings_button, gpointer data) {

    appData *aD = data;
    gtk_overlay_set_clip_overlay(GTK_OVERLAY(aD->overlay),
                                 GTK_WIDGET(aD->settingsGrid), true);
    set_focus_time(data);
    set_break_time(data);
    g_key_file_save_to_file(aD->configFile, "./assets/config.ini", NULL);
    if (aD->sourceID == 0)
        reset_timer(data);
    close_settings(data);
}
void close_settings_on_click(GtkButton *close_settings_button, gpointer data) {
    close_settings(data);
}

void turnoff_alarm(GtkButton *alarm_close_button, gpointer data) {
    appData *aD = data;
    gtk_widget_set_visible(aD->alarmGrid, false);
    gtk_widget_set_sensitive(GTK_WIDGET(aD->grid), true);
    gtk_media_stream_set_playing(GTK_MEDIA_STREAM(aD->alarm), 0);
    reset_timer(data);
}

void turnoff_and_switch_alarm(GtkButton *alarm_switch_button, gpointer data) {
    appData *aD = data;
    gtk_widget_set_visible(aD->alarmGrid, false);
    gtk_widget_set_sensitive(GTK_WIDGET(aD->grid), true);
    gtk_media_stream_set_playing(GTK_MEDIA_STREAM(aD->alarm), 0);
    if (aD->isFocusMode) {
        gtk_widget_remove_css_class(GTK_WIDGET(aD->focusButton),
                                    "action-btn-active");
        gtk_widget_add_css_class(GTK_WIDGET(aD->breakButton),
                                "action-btn-active");
    } else {
        gtk_widget_remove_css_class(GTK_WIDGET(aD->breakButton),
                                    "action-btn-active");
        gtk_widget_add_css_class(GTK_WIDGET(aD->focusButton),
                                "action-btn-active");
    }
    aD->isFocusMode = !aD->isFocusMode;
    reset_timer(data);
}

void open_settings(GtkButton *settings_button, gpointer data) {
    appData *aD = data;
    gtk_widget_set_visible(aD->settingsGrid, true);
    gtk_widget_set_sensitive(GTK_WIDGET(aD->grid), false);
}

void open_alarm_window(gpointer data) {
    appData *aD = data;
    gtk_widget_set_visible(aD->alarmGrid, true);
    gtk_widget_set_sensitive(GTK_WIDGET(aD->grid), false);
}

void switch_to_focus_mode(GtkButton *focus_button, gpointer data) {
    appData *aD = data;
    if (aD->isFocusMode != 1){
        aD->isFocusMode = 1;
        gtk_widget_remove_css_class(GTK_WIDGET(aD->breakButton),
                                    "action-btn-active");
        gtk_widget_add_css_class(GTK_WIDGET(aD->focusButton),
                                 "action-btn-active");
    }
    reset_timer(data);
}

void switch_to_break_mode(GtkButton *break_button, gpointer data) {

    appData *aD = data;
    if (aD->isFocusMode != 0) {
        aD->isFocusMode = 0;
        gtk_widget_remove_css_class(GTK_WIDGET(aD->focusButton),
                                    "action-btn-active");
        gtk_widget_add_css_class(GTK_WIDGET(aD->breakButton), "action-btn-active");
    }
    reset_timer(data);
}

void reset_onClick(GtkButton *reset_button, gpointer data) {
    reset_timer(data);
}

static gboolean calculate_remaining(gpointer data) {

    appData *aD = data;

    gint64 ms = g_get_monotonic_time();

    aD->remainingTotalS = (aD->target - ms + 999999) / 1000000;
    aD->remainingM = aD->remainingTotalS / 60;
    aD->remainingS = aD->remainingTotalS % 60;

    gchar *lbl = g_strdup_printf("%02ld:%02ld", aD->remainingM, aD->remainingS);
    gtk_label_set_text(GTK_LABEL(aD->timerLabel), lbl);
    if (aD->remainingTotalS <= 0) {
        gtk_media_stream_set_playing(GTK_MEDIA_STREAM(aD->alarm), 1);
        gtk_button_set_icon_name(GTK_BUTTON(aD->playButton),
                                 "media-playback-start-symbolic");
        open_alarm_window(data);
        gtk_window_unminimize(GTK_WINDOW(aD->window));
        gtk_window_present(GTK_WINDOW(aD->window));
        return 0;
    }
    return 1;
}

void play_timer(GtkToggleButton *play_button, gpointer data) {

    appData *aD = data;

    if (aD->isFirstClick) {
        aD->target =
            g_get_monotonic_time() +
            ((aD->isFocusMode ? aD->FOCUS_M * 60 : aD->BREAK_M * 60) * 1000000);
        calculate_remaining(data);
        aD->isFirstClick = 0;
    }
    if (gtk_toggle_button_get_active(play_button)) {
        aD->target = g_get_monotonic_time() + aD->remainingTotalS * 1000000;
        gtk_button_set_icon_name(GTK_BUTTON(play_button),
                                 "media-playback-pause-symbolic");
        aD->sourceID =
            g_timeout_add(1000, G_SOURCE_FUNC(calculate_remaining), data);
    } else {
        gtk_button_set_icon_name(GTK_BUTTON(aD->playButton),
                                 "media-playback-start-symbolic");
        if (aD->sourceID != 0) {
            g_source_remove(aD->sourceID);
            aD->sourceID = 0;
        }
    }
}
