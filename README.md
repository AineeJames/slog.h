# slog.h - Single Header C Logging Library

**slog** _(simple log)_ is a small, single-header logging library for C.
It provides structured log levels, source location reporting, optional colorized output, and a customizable handler system.

> Designed to be easy to drop into any C project. Just drop in the header!

## Features

- **Single header** (`slog.h`)
- **Structured log levels**: DEBUG, INFO, WARNING, ERROR, FATAL
- **Source info** (`__FILE__`, `__LINE__`)
- **Custom log handlers**

## Quick Example

```c
#define SLOG_IMPLEMENTATION
#include "slog.h"

int main(void) {
  debug("Debug value: %d", 67);
  info("Application started");
  warning("Low memory");
  error("Failed to open file: %s", "data.txt");
  fatal("Unrecoverable error"); // Exits by default
  return 0;
}
```

Output:

```bash
main.c:5 [DEBUG] Debug value: 67
main.c:6 [INF0] Application started
main.c:7 [WARNING] Low memory
main.c:8 [ERROR] Failed to open file: data.txt
main.c:9 [FATAL] Unrecoverable error
# Exited w/ exit code = 1
```

## Installation

1. Copy `slog.h` into your project
2. Include the implementions in **exactly one** source file:

```c
   #define SLOG_IMPLEMENTATION
   #include "slog.h"

```

3. Include `slog.h` in any other place needed.

## Setting the Log Level

```c
slog_set_level(SLOG_WARNING);
```

Only messages at or above the specified level will be logged.

## Handlers

A **handler** is a function that receives a `Slog_Record` and decides how to output it.

### Built-in Handlers

- `slog_default_handler`: Set by default.
- `slog_color_handler`: Adds ANSI color highlighting for log levels and dims source info. Looks pretty.

### Custom Handlers

You can fully customize logging output by providing your own handler:

```c
void my_handler(Slog_Record *record) {
    fprintf(stderr, "%s:%d [%d] ",
        record->src.file,
        record->src.line,
        record->level);

    vfprintf(stderr, record->fmt, record->args);
    fprintf(stderr, "\n");
}

slog_set_handler(my_handler);
```

### Handler Context (Stateful Logging)

Handlers can recieve a user defined context pointer:

```c
typedef struct {
    FILE *file;
} LoggerCtx;

LoggerCtx ctx = { .file = fopen("app.log", "w") };

void file_handler(Slog_Record *record) {
    LoggerCtx *ctx = record->ctx;
    vfprintf(ctx->file, record->fmt, record->args);
    fprintf(ctx->file, "\n");
}

slog_set_handler(file_handler, .ctx = &ctx);
```

## API Overview

```c
debug(fmt, ...);
info(fmt, ...);
warning(fmt, ...);
error(fmt, ...);
info(fmt, ...);

void slog_set_level(Slog_Level level);

slog_set_handler(Slog_Handler *handler, ...);
Slog_Handler *slog_get_handler(void);
```
