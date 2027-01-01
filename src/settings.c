#include "data.h"
#include "glib.h"

AppConfig* load_app_settings() {

    const gchar *config_path = CONFIG_PATH;
    static AppConfig appCfg;
    gboolean isConfigRead, isConfigWritten;

    GError *error = NULL;

    appCfg.configFile = g_key_file_new();

    isConfigRead = g_key_file_load_from_file(appCfg.configFile, config_path,
                                       G_KEY_FILE_NONE, &error);

    if (!isConfigRead) {

        if (g_error_matches(error, G_FILE_ERROR, G_FILE_ERROR_NOENT)) {
            g_print("Error loading config file: %s\n", error->message);
            g_clear_error(&error);
            g_key_file_set_int64(appCfg.configFile, "USER SETTINGS", "FOCUS_M", 45);
            g_key_file_set_int64(appCfg.configFile, "USER SETTINGS", "BREAK_M", 10);

            isConfigWritten = g_key_file_save_to_file(appCfg.configFile, config_path,NULL);
            if (!isConfigWritten) {
                appCfg.FOCUS_M = 45;
                appCfg.BREAK_M = 10;
                return &appCfg;
            }
        } else {
            appCfg.FOCUS_M = 45;
            appCfg.BREAK_M = 10;
            return &appCfg;
        }
    }

    appCfg.FOCUS_M = g_key_file_get_int64(appCfg.configFile, "USER SETTINGS",
                                          "FOCUS_M", &error);

    if (appCfg.FOCUS_M == 0) {
        if (g_error_matches(error, G_KEY_FILE_ERROR,
                        G_KEY_FILE_ERROR_KEY_NOT_FOUND) || g_error_matches(error,G_KEY_FILE_ERROR, G_KEY_FILE_ERROR_INVALID_VALUE)) {

            g_print("\nError parsing key value: %s", error->message);
            g_clear_error(&error);
            g_key_file_set_int64(appCfg.configFile, "USER SETTINGS", "FOCUS_M", 45);
            g_key_file_save_to_file(appCfg.configFile, config_path,NULL);
        }

        appCfg.FOCUS_M = 45;
    }



    appCfg.BREAK_M = g_key_file_get_int64(appCfg.configFile, "USER SETTINGS",
                                          "BREAK_M", &error);

    if (appCfg.BREAK_M == 0) {
        if (g_error_matches(error, G_KEY_FILE_ERROR,
                        G_KEY_FILE_ERROR_KEY_NOT_FOUND) || g_error_matches(error,G_KEY_FILE_ERROR, G_KEY_FILE_ERROR_INVALID_VALUE)) {

            g_print("\nError parsing key value: %s", error->message);
            g_clear_error(&error);
            g_key_file_set_int64(appCfg.configFile, "USER SETTINGS", "BREAK_M", 10);
            g_key_file_save_to_file(appCfg.configFile, config_path,NULL);
        }

        appCfg.BREAK_M = 10;
    }


    return &appCfg;
}
