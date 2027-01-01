#include "data.h"
#include "glib.h"
#include "gtk/gtk.h"
#include "timer.h"

void activate(GtkApplication *app, gpointer data) {

    AppData *appData;
    GtkCssProvider *css = gtk_css_provider_new();
    GtkMediaStream *alarm;
    AppConfig *appConfig;

    gtk_css_provider_load_from_path(css, "./assets/style.css");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);

    appData->window = gtk_application_window_new(app);
    gtk_window_set_icon_name(GTK_WINDOW(appData->window), "clock-symbolic");
    gtk_window_set_title(GTK_WINDOW(appData->window), "Focus Timer");
    gtk_window_set_default_size(GTK_WINDOW(appData->window), 200, 200);
    gtk_window_set_resizable(GTK_WINDOW(appData->window), false);
    appData->grid = gtk_grid_new();
    appData->settingsGrid = gtk_grid_new();
    appData->alarmGrid = gtk_grid_new();

    appData->overlay = gtk_overlay_new();
    gtk_window_set_child(GTK_WINDOW(appData->window), appData->overlay);
    gtk_overlay_set_child(GTK_OVERLAY(appData->overlay), appData->grid);
    gtk_overlay_add_overlay(GTK_OVERLAY(appData->overlay), appData->settingsGrid);
    gtk_overlay_add_overlay(GTK_OVERLAY(appData->overlay), appData->alarmGrid);
    gtk_widget_set_visible(appData->settingsGrid, false);
    gtk_widget_set_visible(appData->alarmGrid, false);
    gtk_widget_set_halign(appData->grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(appData->grid, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(appData->settingsGrid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(appData->settingsGrid, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(appData->alarmGrid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(appData->alarmGrid, GTK_ALIGN_CENTER);

    appConfig = load_app_settings();

    appData->settingsButton = gtk_button_new_from_icon_name("emblem-system-symbolic");
    gchar *timer_str = g_strdup_printf("%02ld:00", appConfig->FOCUS_M);
    appData->timerLabel = gtk_label_new(timer_str);
    appData->playButton = gtk_toggle_button_new();
    gtk_button_set_icon_name(GTK_BUTTON(appData->playButton),
                             "media-playback-start-symbolic");
    appData->resetButton = gtk_button_new_from_icon_name("view-refresh-symbolic");
    appData->focusButton = gtk_button_new_with_label(" Focus");
    appData->breakButton = gtk_button_new_with_label("Break");

    alarm = gtk_media_file_new();
    gtk_media_file_set_filename(GTK_MEDIA_FILE(alarm), "./assets/alarm.wav");

    appData->settingsHeaderBar = gtk_header_bar_new();
    appData->alarmHeaderBar = gtk_header_bar_new();
    appData->settingsTitleLabel = gtk_label_new("Settings");
    appData->alarmTitleLabel = gtk_label_new("Alarm");
    gtk_header_bar_set_show_title_buttons(GTK_HEADER_BAR(appData->settingsHeaderBar),
                                          0);
    gtk_header_bar_set_show_title_buttons(GTK_HEADER_BAR(appData->alarmHeaderBar), 0);
    gtk_header_bar_set_title_widget(GTK_HEADER_BAR(appData->settingsHeaderBar),
                                    appData->settingsTitleLabel);
    gtk_header_bar_set_title_widget(GTK_HEADER_BAR(appData->alarmHeaderBar),
                                    appData->alarmTitleLabel);

    appData->focusSpinButton = gtk_spin_button_new_with_range(1, 60, 1);
    appData->breakSpinButton = gtk_spin_button_new_with_range(1, 60, 1);
    appData->focusSettingLabel = gtk_label_new("Focus time:");
    appData->breakSettingLabel = gtk_label_new("Break time:");
    appData->applySettingsButton = gtk_button_new_with_label("Apply Settings");
    appData->closeSettingsButton =
        gtk_button_new_from_icon_name("window-close-symbolic");
    gtk_header_bar_pack_end(GTK_HEADER_BAR(appData->settingsHeaderBar),
                            appData->closeSettingsButton);

    appData->alarmLabel = gtk_label_new("Time's up!");
    appData->alarmSwitchButton = gtk_button_new_with_label("Turn off and switch mode");
    appData->alarmCloseButton = gtk_button_new_from_icon_name("window-close-symbolic");
    gtk_header_bar_pack_end(GTK_HEADER_BAR(appData->alarmHeaderBar),
                            appData->alarmCloseButton);

    gtk_widget_add_css_class(GTK_WIDGET(appData->timerLabel), "timer-label");
    gtk_widget_add_css_class(GTK_WIDGET(appData->playButton), "play-btn");
    gtk_widget_add_css_class(GTK_WIDGET(appData->settingsButton), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(appData->resetButton), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(appData->focusButton), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(appData->focusButton), "action-btn-active");
    gtk_widget_add_css_class(GTK_WIDGET(appData->breakButton), "action-btn");
    gtk_widget_add_css_class(GTK_WIDGET(appData->grid), "grid");
    gtk_widget_add_css_class(GTK_WIDGET(appData->settingsGrid), "settings-grid");
    gtk_widget_add_css_class(GTK_WIDGET(appData->settingsHeaderBar),
                             "settings-header");
    gtk_widget_add_css_class(GTK_WIDGET(appData->applySettingsButton),
                             "apply-settings-btn");

    gtk_widget_add_css_class(GTK_WIDGET(appData->alarmHeaderBar), "settings-header");
    gtk_widget_add_css_class(GTK_WIDGET(appData->alarmGrid), "alarm-grid");
    gtk_widget_add_css_class(GTK_WIDGET(appData->alarmSwitchButton),"alarm-switch-btn");
    gtk_widget_set_cursor_from_name(appData->playButton, "pointer");
    gtk_widget_set_cursor_from_name(appData->settingsButton, "pointer");
    gtk_widget_set_cursor_from_name(appData->resetButton, "pointer");
    gtk_widget_set_cursor_from_name(appData->focusButton, "pointer");
    gtk_widget_set_cursor_from_name(appData->breakButton, "pointer");

    gtk_grid_attach(GTK_GRID(appData->grid), appData->settingsButton, 22, 0, 2, 1);
    gtk_grid_attach(GTK_GRID(appData->grid), appData->timerLabel, 0, 1, 24, 24);
    gtk_grid_attach(GTK_GRID(appData->grid), appData->playButton, 11, 30, 1, 1);
    gtk_grid_attach(GTK_GRID(appData->grid), appData->resetButton, 0, 0, 2, 2);
    gtk_grid_attach(GTK_GRID(appData->grid), appData->focusButton, 8, 30, 2, 2);
    gtk_grid_attach(GTK_GRID(appData->grid), appData->breakButton, 14, 30, 2, 2);

    gtk_grid_set_row_spacing(GTK_GRID(appData->settingsGrid), 8);
    gtk_grid_attach(GTK_GRID(appData->settingsGrid), appData->settingsHeaderBar, 0, 0, 20, 1);
    gtk_grid_attach(GTK_GRID(appData->settingsGrid), appData->focusSettingLabel, 5, 2, 4, 2);
    gtk_grid_attach(GTK_GRID(appData->settingsGrid), appData->focusSpinButton, 12, 2, 2, 2);
    gtk_grid_attach(GTK_GRID(appData->settingsGrid), appData->breakSettingLabel, 5, 4, 4, 2);
    gtk_grid_attach(GTK_GRID(appData->settingsGrid), appData->breakSpinButton, 12, 4, 2, 2);
    gtk_grid_attach(GTK_GRID(appData->settingsGrid), appData->applySettingsButton, 12, 8, 2,
                    2);

    gtk_grid_set_row_spacing(GTK_GRID(appData->settingsGrid), 20);
    gtk_grid_attach(GTK_GRID(appData->alarmGrid), appData->alarmHeaderBar, 0, 0, 20, 1);
    gtk_grid_attach(GTK_GRID(appData->alarmGrid), appData->alarmLabel, 10, 4, 2, 2);
    gtk_grid_attach(GTK_GRID(appData->alarmGrid), appData->alarmSwitchButton, 10, 8, 2, 2);

    appData->sourceID = 0;
    appData->isFirstClick = 1;
    appData->isFocusMode = 1;

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(appData->focusSpinButton), appData->FOCUS_M);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(appData->breakSpinButton), appData->BREAK_M);
    g_signal_connect(appData->playButton, "toggled", G_CALLBACK(play_timer), appData);
    g_signal_connect(appData->resetButton, "clicked", G_CALLBACK(reset_onClick), appData);
    g_signal_connect(appData->focusButton, "clicked", G_CALLBACK(switch_to_focus_mode),
                     appData);
    g_signal_connect(appData->breakButton, "clicked", G_CALLBACK(switch_to_break_mode),
                     appData);
    g_signal_connect(appData->settingsButton, "clicked", G_CALLBACK(open_settings),
                     appData);
    g_signal_connect(appData->closeSettingsButton, "clicked",
                     G_CALLBACK(close_settings_on_click), appData);
    g_signal_connect(appData->applySettingsButton, "clicked",
                     G_CALLBACK(apply_settings), appData);
    g_signal_connect(appData->alarmCloseButton, "clicked", G_CALLBACK(turnoff_alarm),
                     appData);
    g_signal_connect(appData->alarmSwitchButton, "clicked",
                     G_CALLBACK(turnoff_and_switch_alarm), appData);
    gtk_window_present(GTK_WINDOW(appData->window));
}












