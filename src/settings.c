#include "data.h"
#include "glib.h"

AppConfig* load_app_settings() {

    static AppConfig appCfg;
    gboolean isConfigRead, isConfigWritten;

    appCfg.configFile = g_key_file_new();

    isConfigRead = g_key_file_load_from_file(appCfg.configFile, "./assets/config.ini",
                                       G_KEY_FILE_NONE, NULL);

    if (!isConfigRead) {
        g_key_file_set_int64(appCfg.configFile, "USER SETTINGS", "FOCUS_M", 11);
        g_key_file_set_int64(appCfg.configFile, "USER SETTINGS", "BREAK_M", 11);
        g_key_file_save_to_file(appCfg.configFile, "./assets/config.ini",NULL);
        }

    appCfg.FOCUS_M =
            g_key_file_get_int64(appCfg.configFile, "USER SETTINGS", "FOCUS_M", NULL);

    appCfg.BREAK_M =
        g_key_file_get_int64(appCfg.configFile, "USER SETTINGS", "BREAK_M", NULL);

    return &appCfg;
}
