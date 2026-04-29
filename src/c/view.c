#include <pebble.h>
#include "view.h"

static Window * s_window;
static TextLayer * s_timer_display;
static TextLayer * s_phase_display;
static TextLayer * s_status_display;
static char * s_timer_display_buffer;
static char * s_phase_display_buffer;
static char * s_status_display_buffer;

// window handler
static void window_load(Window * window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  
  // set up text layers, images, graphics, etc.
  s_timer_display = text_layer_create(GRect(0, 90, bounds.size.w, 40));
  text_layer_set_text_alignment(s_timer_display, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_timer_display));
  
  s_phase_display = text_layer_create(GRect(0, 110, bounds.size.w, 40));
  text_layer_set_text_alignment(s_phase_display, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_phase_display));
  
  s_status_display = text_layer_create(GRect(0, 130, bounds.size.w, 40));
  text_layer_set_text_alignment(s_status_display, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_status_display));
}

// other window handler. Called when the window is destroyed.
static void window_unload(Window * window) {
  text_layer_destroy(s_timer_display);
  text_layer_destroy(s_phase_display);
  text_layer_destroy(s_status_display);
  
  // I'm not sure if the text_layers being destroyed also frees the char * they keep.
  if (s_timer_display_buffer != NULL) {
    free(s_timer_display_buffer);  
  }
  
  if (s_phase_display_buffer != NULL) {
    free(s_phase_display_buffer);
  }
  
  if (s_status_display_buffer != NULL) {
    free(s_status_display_buffer);
  }
}

void view_init() {
  s_window = window_create();
  //window_set_click_config_provider(s_window, click_config_provider); // The controller will deal with input.
  window_set_window_handlers(s_window, (WindowHandlers) {
    .load = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, true);
}

void view_deinit() {
  window_destroy(s_window);
}

// ----------------------------------

Window * timer_view_get_window() {
  return s_window;
}

void view_set_time_display_text(char * buffer) {
  if (s_timer_display_buffer != NULL) {
    free(s_timer_display_buffer);
  }
  // Makes a new copy of the string, instead of keeping the input char* or string literal.
  s_timer_display_buffer = malloc(strlen(buffer) + 1); // strlen doesn't count the null terminator, so we add 1.
  strcpy(s_timer_display_buffer, buffer);
  text_layer_set_text(s_timer_display, s_timer_display_buffer);
}

void view_set_phase_display_text(char * buffer) {
  if (s_phase_display_buffer != NULL) {
    free(s_phase_display_buffer);
  }
  // Makes a new copy of the string, instead of keeping the original char* or string literal.
  s_phase_display_buffer = malloc(strlen(buffer) + 1); // strlen doesn't count the null terminator, so we add 1.
  strcpy(s_phase_display_buffer, buffer);
  text_layer_set_text(s_phase_display, s_phase_display_buffer);
}

void view_set_status_display_text(char * buffer) {
  if (s_status_display_buffer != NULL) {
    free(s_status_display_buffer);
  }
    s_status_display_buffer = malloc(strlen(buffer) + 1);
    strcpy(s_status_display_buffer, buffer);
    text_layer_set_text(s_status_display, s_status_display_buffer);
}

char * view_get_time_display_buffer() {
  return s_timer_display_buffer;
}