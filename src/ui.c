#include "data.h"
#include "glib.h"
#include "glibconfig.h"
#include "gtk/gtk.h"
#include "timer.h"

void activate(GtkApplication *app, gpointer data) {
    GtkWidget *window, *play_button, *settings_button, *reset_button, *grid,
        *settings_grid, *timer_label, *focus_button, *toggle_mode_button,
        *break_button, *overlay, *focus_spin_button, *break_spin_button,
        *focus_setting_text, *break_setting_text, *close_settings_button,
        *apply_settings_button, *settings_header_bar, *settings_header_layout,
        *settings_title_label, *alarm_grid, *alarm_header_bar,
        *alarm_title_label, *alarm_close_button, *alarm_label,
        *alarm_switch_button;

    GtkCssProvider *css = gtk_css_provider_new();
    GtkMediaStream *alarm;
    GKeyFile *config_file;

    gtk_css_provider_load_from_path(css, "./assets/style.css");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);

    window = gtk_application_window_new(app);
    gtk_window_set_icon_name(GTK_WINDOW(window), "clock-symbolic");
    gtk_window_set_title(GTK_WINDOW(window), "Focus Timer");
    gtk_window_set_default_size(GTK_WINDOW(window), 200, 200);
    gtk_window_set_resizable(GTK_WINDOW(window), false);
    grid = gtk_grid_new();
    settings_grid = gtk_grid_new();
    alarm_grid = gtk_grid_new();

    overlay = gtk_overlay_new();
    gtk_window_set_child(GTK_WINDOW(window), overlay);
    gtk_overlay_set_child(GTK_OVERLAY(overlay), grid);
    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), settings_grid);
    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), alarm_grid);
    gtk_widget_set_visible(settings_grid, false);
    gtk_widget_set_visible(alarm_grid, false);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(settings_grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(settings_grid, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(alarm_grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(alarm_grid, GTK_ALIGN_CENTER);

    config_file = g_key_file_new();
    g_key_file_load_from_file(config_file, "./assets/config.ini",
                              G_KEY_FILE_NONE, NULL);

    gint64 FOCUS_M =
        g_key_file_get_integer(config_file, "USER SETTINGS", "FOCUS_M", NULL);
    gint64 BREAK_M =
        g_key_file_get_integer(config_file, "USER SETTINGS", "BREAK_M", NULL);

    settings_button = gtk_button_new_from_icon_name("emblem-system-symbolic");
    gchar *timer_str = g_strdup_printf("%02ld:00", FOCUS_M);
    timer_label = gtk_label_new(timer_str);
    play_button = gtk_toggle_button_new();
    gtk_button_set_icon_name(GTK_BUTTON(play_button),
                             "media-playback-start-symbolic");
    reset_button = gtk_button_new_from_icon_name("view-refresh-symbolic");
    focus_button = gtk_button_new_with_label(" Focus");
    break_button = gtk_button_new_with_label("Break");

    alarm = gtk_media_file_new();
    gtk_media_file_set_filename(GTK_MEDIA_FILE(alarm), "./assets/alarm.wav");

    settings_header_bar = gtk_header_bar_new();
    alarm_header_bar = gtk_header_bar_new();
    settings_title_label = gtk_label_new("Settings");
    alarm_title_label = gtk_label_new("Alarm");
    gtk_header_bar_set_show_title_buttons(GTK_HEADER_BAR(settings_header_bar),
                                          0);
    gtk_header_bar_set_show_title_buttons(GTK_HEADER_BAR(alarm_header_bar), 0);
    gtk_header_bar_set_title_widget(GTK_HEADER_BAR(settings_header_bar),
                                    settings_title_label);
    gtk_header_bar_set_title_widget(GTK_HEADER_BAR(alarm_header_bar),
                                    alarm_title_label);

    focus_spin_button = gtk_spin_button_new_with_range(1, 60, 1);
    break_spin_button = gtk_spin_button_new_with_range(1, 60, 1);
    focus_setting_text = gtk_label_new("Focus time:");
    break_setting_text = gtk_label_new("Break time:");
    apply_settings_button = gtk_button_new_with_label("Apply Settings");
    close_settings_button =
        gtk_button_new_from_icon_name("window-close-symbolic");
    gtk_header_bar_pack_end(GTK_HEADER_BAR(settings_header_bar),
                            close_settings_button);

    alarm_label = gtk_label_new("Time's up!");
    alarm_switch_button = gtk_button_new_with_label("Turn off and switch mode");
    alarm_close_button = gtk_button_new_from_icon_name("window-close-symbolic");
    gtk_header_bar_pack_end(GTK_HEADER_BAR(alarm_header_bar),
                            alarm_close_button);

    gtk_widget_add_css_class(GTK_WIDGET(timer_label), "timer-label");
    gtk_widget_add_css_class(GTK_WIDGET(play_button), "play-btn");
    gtk_widget_add_css_class(GTK_WIDGET(settings_button), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(reset_button), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(focus_button), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(break_button), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(grid), "grid");
    gtk_widget_add_css_class(GTK_WIDGET(settings_grid), "settings-grid");
    gtk_widget_add_css_class(GTK_WIDGET(settings_header_bar),
                             "settings-header");
    gtk_widget_add_css_class(GTK_WIDGET(apply_settings_button),
                             "apply-settings-btn");

    gtk_widget_add_css_class(GTK_WIDGET(focus_button), "action-btn-active");


    gtk_widget_add_css_class(GTK_WIDGET(alarm_header_bar), "settings-header");
    gtk_widget_add_css_class(GTK_WIDGET(alarm_grid), "alarm-grid");
    gtk_widget_add_css_class(GTK_WIDGET(alarm_switch_button),"alarm-switch-btn");
    gtk_widget_set_cursor_from_name(play_button, "pointer");
    gtk_widget_set_cursor_from_name(settings_button, "pointer");
    gtk_widget_set_cursor_from_name(reset_button, "pointer");
    gtk_widget_set_cursor_from_name(focus_button, "pointer");
    gtk_widget_set_cursor_from_name(break_button, "pointer");

    gtk_grid_attach(GTK_GRID(grid), settings_button, 22, 0, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), timer_label, 0, 1, 24, 24);
    gtk_grid_attach(GTK_GRID(grid), play_button, 11, 30, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), reset_button, 0, 0, 2, 2);
    gtk_grid_attach(GTK_GRID(grid), focus_button, 8, 30, 2, 2);
    gtk_grid_attach(GTK_GRID(grid), break_button, 14, 30, 2, 2);

    gtk_grid_set_row_spacing(GTK_GRID(settings_grid), 8);
    gtk_grid_attach(GTK_GRID(settings_grid), settings_header_bar, 0, 0, 20, 1);
    gtk_grid_attach(GTK_GRID(settings_grid), focus_setting_text, 5, 2, 4, 2);
    gtk_grid_attach(GTK_GRID(settings_grid), focus_spin_button, 12, 2, 2, 2);
    gtk_grid_attach(GTK_GRID(settings_grid), break_setting_text, 5, 4, 4, 2);
    gtk_grid_attach(GTK_GRID(settings_grid), break_spin_button, 12, 4, 2, 2);
    gtk_grid_attach(GTK_GRID(settings_grid), apply_settings_button, 12, 8, 2,
                    2);

    gtk_grid_set_row_spacing(GTK_GRID(settings_grid), 20);
    gtk_grid_attach(GTK_GRID(alarm_grid), alarm_header_bar, 0, 0, 20, 1);
    gtk_grid_attach(GTK_GRID(alarm_grid), alarm_label, 10, 4, 2, 2);
    gtk_grid_attach(GTK_GRID(alarm_grid), alarm_switch_button, 10, 8, 2, 2);

    static appData ad;
    ad.timerLabel = timer_label;
    ad.focusButton = focus_button;
    ad.breakButton = break_button;
    ad.playButton = play_button;
    ad.resetButton = reset_button;
    ad.settingsGrid = settings_grid;
    ad.grid = grid;
    ad.alarmGrid = alarm_grid;
    ad.focusSpinButton = focus_spin_button;
    ad.breakSpinButton = break_spin_button;
    ad.configFile = config_file;
    ad.overlay = overlay;
    ad.alarm = alarm;
    ad.FOCUS_M =
        g_key_file_get_integer(config_file, "USER SETTINGS", "FOCUS_M", NULL);
    ad.BREAK_M =
        g_key_file_get_integer(config_file, "USER SETTINGS", "BREAK_M", NULL);
    ad.sourceID = 0;
    ad.isFirstClick = 1;
    ad.isFocusMode = 1;
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(focus_spin_button), ad.FOCUS_M);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(break_spin_button), ad.BREAK_M);
    g_signal_connect(play_button, "toggled", G_CALLBACK(play_timer), &ad);
    g_signal_connect(reset_button, "clicked", G_CALLBACK(reset_onClick), &ad);
    g_signal_connect(focus_button, "clicked", G_CALLBACK(switch_to_focus_mode),
                     &ad);
    g_signal_connect(break_button, "clicked", G_CALLBACK(switch_to_break_mode),
                     &ad);
    g_signal_connect(settings_button, "clicked", G_CALLBACK(open_settings),
                     &ad);
    g_signal_connect(close_settings_button, "clicked",
                     G_CALLBACK(close_settings), &ad);
    g_signal_connect(apply_settings_button, "clicked",
                     G_CALLBACK(apply_settings), &ad);
    g_signal_connect(alarm_close_button, "clicked", G_CALLBACK(turnoff_alarm),
                     &ad);
    g_signal_connect(alarm_switch_button, "clicked",
                     G_CALLBACK(turnoff_and_switch_alarm), &ad);
    gtk_window_present(GTK_WINDOW(window));
}












