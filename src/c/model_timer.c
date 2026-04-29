#include <pebble.h>
#include "model_timer.h"

// I'll let the model have a static struct since the model is core of the app.
static Model_Timer * timer;

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  // decrement the time remaining.
  // Either use this to decrement and check the time remaining or create an app timer.
  // App timer would probably be more proper. This is easier to get going though.
  
  // Decrement time as long as it hasn't reached zero yet.
  // Don't do anything but change the status when the time hits zero.
  if (timer->time_remaining > 0) {
    timer->time_remaining = timer->time_remaining - 1;  
  } else if (timer->time_remaining <= 0) {
    model_timer_done(timer);
  }
  
  // tell controller that a tick has occurred. Give it some info to give the view.
  if (timer->callback != NULL) {
    timer->callback(timer->time_remaining, timer->status, timer->phase);
  }
}

static void tick_sub() {
  tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
}

static void tick_unsub() {
  tick_timer_service_unsubscribe();
}

void model_timer_set_time(Model_Timer * timer, int32_t first_time, int32_t second_time) {
  timer->first_time = first_time;
  timer->second_time = second_time;
  timer->time_remaining = first_time;
}

// Only changes the timer phase if the timer is done.
static void change_phase(Model_Timer * timer) {
  if (timer->status == TIMER_DONE) {
    switch (timer->phase) {
      case TIMER_PHASE_FIRST_TIMER:
        timer->phase = TIMER_PHASE_SECOND_TIMER;
        break;
      case TIMER_PHASE_SECOND_TIMER:
        timer->phase = TIMER_PHASE_FIRST_TIMER;
        break;
      default:
        // idk. I'll deal with this later.
        break;
    }
  }
}

void model_timer_start(Model_Timer * timer) {
  // Timer already running
  if (timer->status == TIMER_RUNNING) {
    return;
  }
  
  // Change which timer phase to use next if the timer has already finished.
  change_phase(timer);
  
  // Set the time, status to running, and start the tick service. The tick handler will handle the rest.
//   if ()
  timer->status = TIMER_RUNNING;
  if (timer->phase == TIMER_PHASE_FIRST_TIMER) {
    timer->time_remaining = timer->first_time;
  } else if (timer->phase == TIMER_PHASE_SECOND_TIMER) {
    timer->time_remaining = timer->second_time;
  }
  
  // set up app timer here
  // maybe get the tick timer subscription going here too.
  tick_sub();
}

void model_timer_pause(Model_Timer * timer) {
  timer->status = TIMER_PAUSED;
  tick_unsub();
  
  // stop the app timer here.
  // maybe stop the tick timer? Or get set a flag to get the tick timer callback to stop
  //  decrementing the time_remaining.
}

void model_timer_resume(Model_Timer * timer) {
  if (timer->status != TIMER_PAUSED) {
    return;
  }
  timer->status = TIMER_RUNNING;
  tick_sub();
}

void model_timer_reset(Model_Timer * timer) {
  timer->status = TIMER_STOPPED;
  timer->time_remaining = timer->first_time;
  timer->phase = TIMER_PHASE_FIRST_TIMER;
  tick_unsub();
}

void model_timer_done(Model_Timer * timer) {
  timer->status = TIMER_DONE;
  tick_unsub();
}

// Decide if the button press that called this function should start, pause, or unpause this timer.
void model_timer_action_button(){
  switch (timer->status) {
    case TIMER_RUNNING:
      model_timer_pause(timer);
      break;
    case TIMER_PAUSED:
      model_timer_resume(timer);
      break;
    case TIMER_STOPPED:
      model_timer_start(timer);
      break;
    case TIMER_DONE:
      model_timer_start(timer);
      break;
    default:
      break;
  }
}

void model_timer_reset_button() {
  model_timer_reset(timer);
}

void model_init(uint32_t first_time, uint32_t second_time, tick_callback callback) {
  // Note: static pointer declarations get compiled to be NULL at first.
  if (timer == NULL) {
    timer = malloc(sizeof(Model_Timer));  
  }
  model_timer_set_time(timer, first_time, second_time);
  timer->callback = callback;
  timer->status = TIMER_STOPPED;
  timer->phase = TIMER_PHASE_FIRST_TIMER;
  //tick_sub();
}

void model_deinit() {
  free(timer);
}

Model_Timer * get_model_timer() {
  return timer;
}