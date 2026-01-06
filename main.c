#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>

#define SLOG_IMPLEMENTATION
#include "slog.h"

typedef struct {
  int error_count;
  bool fatal;
} Engine;

static void engine_handler(Slog_Record *record) {
  Engine *engine = record->ctx;

  if (record->level == SLOG_ERROR) {
    engine->error_count++;

    printf("[ENGINE::ERROR] ");
    vprintf(record->fmt, record->args);
    printf("\n");
  }
  if (record->level == SLOG_FATAL) {
    printf("[ENGINE::FATAL] ");
    vprintf(record->fmt, record->args);
    printf("\n");
  }

  if (record->level == SLOG_FATAL) {
    engine->fatal = true;
  }
}

int main() {
  Engine engine = {0};

  info("Running main.c...");

  Slog_Handler *save = slog_get_handler();
  {
    slog_set_handler(engine_handler, .ctx = &engine);
    error("Add 1 error...");
    fatal("will set fatal flag");
  }
  slog_set_handler(save);

  debug("engine.error_count = %d (should be 1).", engine.error_count);
  debug("engine.fatal = %s (should be true).", engine.fatal ? "true" : "false");
}
