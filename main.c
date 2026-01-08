#include <stdbool.h>
#include <stdio.h>

#define SLOG_IMPLEMENTATION
#include "slog.h"

typedef struct {
  int error_count;
  bool exit;
} Engine;

void slog_engine_handler(Slog_Record *record) {
  Engine *engine = record->ctx;

  printf("%s:%d [engine::", record->src.file, record->src.line);

  switch (record->level) {
  case SLOG_DEBUG:
    printf("debug");
    break;
  case SLOG_INFO:
    printf("info");
    break;
  case SLOG_WARNING:
    printf("warn");
    break;
  case SLOG_ERROR:
    printf("error");
    engine->error_count++;
    break;
  case SLOG_FATAL:
    printf("fatal");
    engine->exit = true;
    break;
  }

  printf("] ");
  vprintf(record->fmt, record->args);
  printf("\n");
}

int main() {
  Engine engine = {0};

  slog_set_handler(slog_engine_handler, .ctx = &engine);
  slog_set_level(SLOG_INFO);

  debug("This debug message will not print...");

  info("Starting engine!");

  while (!engine.exit) {
    warning("That memory looks a bit corrupt...");
    error("Shoot, it really was!");
    fatal("Welp, I can't do anything anymore, exiting!");
  }

  return 0;
}
