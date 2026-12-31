#ifndef TIMER_H_
#define TIMER_H_

#include "glib.h"
#include <gtk/gtk.h>

void reset_timer(gpointer data);

void set_focus_time(gpointer data);
void set_break_time(gpointer data);

void switch_to_focus_mode(GtkButton *focus_button, gpointer data);
void switch_to_break_mode(GtkButton *break_button, gpointer data);

void reset_onClick(GtkButton *reset_button, gpointer data);

static gboolean calculate_remaining(gpointer data);
void play_timer(GtkToggleButton *play_button, gpointer data);

void close_settings_on_click(GtkButton *close_settings_button, gpointer data);
void open_settings(GtkButton *settings_button, gpointer data);
void apply_settings(GtkButton *apply_settings_button, gpointer data);

void turnoff_alarm(GtkButton *alarm_close_button, gpointer data);
void turnoff_and_switch_alarm(GtkButton *alarm_switch_button, gpointer data);

#endif // TIMER_H_
