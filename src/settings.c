#include "data.h"
#include "glib.h"


AppConfig* load_app_settings() {

    static AppConfig appCfg;


    appCfg.configFile = g_key_file_new();

   g_key_file_load_from_file(appCfg.configFile, "./assets/config.ini",
                                  G_KEY_FILE_NONE, NULL);
    appCfg.FOCUS_M =
            g_key_file_get_integer(appCfg.configFile, "USER SETTINGS", "FOCUS_M", NULL);

    appCfg.BREAK_M =
        g_key_file_get_integer(appCfg.configFile, "USER SETTINGS", "BREAK_M", NULL);



    return &appCfg;
}
