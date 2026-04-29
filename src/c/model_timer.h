#pragma once
#include <pebble.h>

typedef enum {
  TIMER_STOPPED = 0,
  TIMER_RUNNING = 1,
  TIMER_PAUSED = 2,
  TIMER_DONE = 3
} Timer_Status;

typedef enum {
  TIMER_PHASE_FIRST_TIMER = 0,
  TIMER_PHASE_SECOND_TIMER = 1
} Timer_Phase;

typedef void (* tick_callback)(uint32_t, Timer_Status, Timer_Phase);

typedef struct Model_Timer {
  uint32_t time_remaining;
  uint32_t first_time;
  uint32_t second_time;
  Timer_Status status;
  Timer_Phase phase;
  tick_callback callback;
  //AppTimer * timer;
  
} Model_Timer;

void model_init(uint32_t first_time, uint32_t second_time, tick_callback callback);
void model_deinit();
void model_timer_set_time(Model_Timer * timer, int32_t first_time, int32_t second_time);
void model_timer_start(Model_Timer * timer);
void model_timer_pause(Model_Timer * timer);
void model_timer_reset(Model_Timer * timer);
void model_timer_stop(Model_Timer * timer);
void model_timer_resume(Model_Timer * timer);
void model_timer_done(Model_Timer * timer);
void model_timer_action_button();
void model_timer_reset_button();
Model_Timer * get_model_timer();