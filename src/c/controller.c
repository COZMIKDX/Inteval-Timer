#include <pebble.h>
#include "controller.h"
#include "view.h"
#include "src/c/model_timer.h"

static Model_Timer * timer;
static Window * view_window;
static char texts[2][16] = {"hell yeah", "fuck yeah"};
static int texts_index = 1;

static void update_status_display() {
  switch (timer->status) {
    case TIMER_RUNNING:
      view_set_status_display_text("Running");
      break;
    case TIMER_PAUSED:
      view_set_status_display_text("Paused");
      break;
    case TIMER_STOPPED:
      view_set_status_display_text("Not Running");
      break;
    case TIMER_DONE:
      view_set_status_display_text("Done");
    default:
      break;
  }
}

static void select_click_handler(ClickRecognizerRef recognizer, void *context) {
  model_timer_action_button();
  update_status_display();
}

static void up_click_handler(ClickRecognizerRef recognizer, void *context) {
  update_status_display();
}

static void down_click_handler(ClickRecognizerRef recognizer, void *context) {
  model_timer_reset_button();
  update_status_display();
}

static void click_config_provider(void *context) {
  window_single_click_subscribe(BUTTON_ID_SELECT, select_click_handler);
  window_single_click_subscribe(BUTTON_ID_UP, up_click_handler);
  window_single_click_subscribe(BUTTON_ID_DOWN, down_click_handler);
}

static void seconds_to_clock_format(uint32_t timer_seconds, char * buffer, uint8_t buffer_size) {
  uint32_t minutes = timer_seconds / 60;
  uint32_t seconds = timer_seconds % 60;
  snprintf(buffer, buffer_size, "%02lu:%02lu", (unsigned long) minutes, (unsigned long) seconds);
}

static uint32_t minutes_to_seconds(uint32_t minutes) {
  return minutes * 60;
}

// Give this to the model to call every second. Do stuff with the view.
// right now, I have logic here for setting the various text layers in the view.
// I was thinking that maybe I should do that in the view but I'd need to include the model there
// for the enums, which is not very MVC
static void timer_callback(uint32_t time_remaining, Timer_Status status, Timer_Phase phase) {
  uint8_t num_chars = 8;
  char * buffer = malloc(sizeof(char) * num_chars);
  seconds_to_clock_format(time_remaining, buffer, sizeof(char) * num_chars);
  view_set_time_display_text(buffer);
  free(buffer);
  
  switch (phase) {
    case TIMER_PHASE_FIRST_TIMER:
      view_set_phase_display_text("First Timer");
      break;
    case TIMER_PHASE_SECOND_TIMER:
      view_set_phase_display_text("Second Timer");
  }
  
  
}

void init_app() {
  view_init();
  view_window = timer_view_get_window();
  
//   uint32_t seconds1 = 10;
//   uint32_t seconds2 = 5;
//   model_init(minutes_to_seconds(2), minutes_to_seconds(1), timer_callback);
  model_init(10, 3, timer_callback);
  timer = get_model_timer();
  model_timer_start(timer);
  
  window_set_click_config_provider(view_window, click_config_provider);
  view_set_time_display_text("HELL YEAH");
}

void deinit_app() {
  view_deinit();
  model_deinit();
}