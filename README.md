# GTK4 Light Focus Timer

This program was developed as a recreational programing practice, to learn about the world of GTK, help myself with time management and avoid overworking for long periods of time. 

Program was kept basic on purpose without loosing on any truly useful feature. It is a useful everyday tool, and many similar applications can be found. However, I wanted to develop something light-weight and it is always more enjoyable to use programs that I developed for my exact needs.

### Details of the program:
- Program is using only GLib and GTK4 functions no other libraries or any other abstraction was used.
- To remember user preferences `config.ini` file was used, which currently only holds the values for preferred `FOCUS_M` and `BREAK_M`. If program fails to read or open config file, errors are managed in a way to replace it or it's content accordingly.
- Program currently has a limit of 60 minutes for both modes, which could be extended however it is unnecessary at this point.
- It only allows to setup the timers minute based and seconds are currently not configurable.
- There are two main modes, focus and break. Each mode has a button to alternate between them.
- Three additional buttons were used for resetting the timer, toggle button to start and stop the timer and settings button.
- Settings menu is used as an overlay and consist of 2 configuration button for focus and break minutes and a button to apply the settings.
- The alarm sound is currently loaded from the "alarm.wav" file, once the time's up alarm window will appear. Closing the window resets the timer and keeps the current mode, and clicking button resets and switches mode.

### TO BE IMPROVED:
- When the window is minimized app will go to the system tray and work there, when times up it needs to be unminimized however there are currently challenges to do this on certain window managers.
- Improve variable sizes. (LOOKS LIKE ONLY IMPROVMENTS ARE THE INT64s at this point.)
- Reduce the amount of lines, where there are multiple css assignments and grid attachments.
- Add settings for window sizing.
- Change the main program icon.

