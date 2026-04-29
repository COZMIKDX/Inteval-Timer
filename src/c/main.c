#include <pebble.h>
#include "src/c/controller.h"

static void init(void) {
  init_app();
}

static void deinit(void) {
  deinit_app();  
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
