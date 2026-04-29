#pragma once
#include <pebble.h>

Window * timer_view_get_window();
void view_set_time_display_text(char * buffer);
void view_set_phase_display_text(char * buffer);
void view_set_status_display_text(char * buffer);
char * view_get_time_display_buffer();
void view_init();
void view_deinit();